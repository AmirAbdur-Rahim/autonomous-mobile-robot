#include "wireless.h"

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <string.h>

#include "config.h"
#include "gripper.h"
#include "motor_driver.h"
#include "navigation.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#define ROBOT_SSID ""
#define ROBOT_PASSWORD ""
#endif

namespace {
WiFiUDP udp;
bool online = false;
bool manual = false;

struct Axis {
  int value = 0;
  uint32_t lastUpdate = 0;

  bool parse(const char* packet, const char* prefix) {
    const size_t length = strlen(prefix);
    if (strncmp(packet, prefix, length)) return false;
    const char* digits = packet + length;
    const bool negative = *digits == '-';
    if (negative) ++digits;
    if (!*digits) return false;
    int magnitude = 0;
    while (*digits) {
      if (*digits < '0' || *digits > '9') return false;
      magnitude = magnitude * 10 + (*digits++ - '0');
      if (magnitude > cfg::stickLimit) return false;
    }
    if (magnitude < cfg::stickDeadband) magnitude = 0;
    value = negative ? -magnitude : magnitude;
    lastUpdate = millis();
    return true;
  }

  int current(uint32_t now) {
    if (now - lastUpdate >= cfg::leaseMs) value = 0;
    return value;
  }
};

Axis stickX, stickY;

void handlePacket(const char* packet) {
  if (!strcmp(packet, "STOP") || !strcmp(packet, "Back Press") ||
      !strcmp(packet, "Start Press")) {
    stopDrive();
    return;
  }
  if (!manual) return;
  if (stickX.parse(packet, "L Stick X Value ") || stickY.parse(packet, "L Stick Y Value "))
    return;
  gripperCommand(packet);
}
}  // namespace

void wirelessBegin() {
  if (!ROBOT_SSID[0] || !ROBOT_PASSWORD[0]) return;
  WiFi.begin(ROBOT_SSID, ROBOT_PASSWORD);
  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && uint32_t(millis() - start) < cfg::connectTimeoutMs) {
    delay(cfg::connectPollMs);
  }
  if (WiFi.status() == WL_CONNECTED) {
    online = udp.begin(cfg::port);
    if (online) Serial.println(WiFi.localIP());
  }
}

bool wirelessOnline() {
  return online;
}
bool manualActive() {
  return manual;
}

void stopDrive() {
  manual = false;
  stickX = stickY = {};
  routeCancel();
}

void startManual() {
  if (!online || routeState() != Route::idle) return;
  stopDrive();
  manual = true;
}

void pollWireless() {
  if (!online) return;
  if (WiFi.status() != WL_CONNECTED) {
    online = false;
    if (manual) stopDrive();
    return;
  }

  const int size = udp.parsePacket();
  if (size > 0) {
    char packet[64];
    const int received = udp.read(reinterpret_cast<uint8_t*>(packet), sizeof(packet) - 1);
    if (size < int(sizeof(packet)) && received == size && !memchr(packet, 0, received)) {
      packet[received] = 0;
      handlePacket(packet);
    }
  }
  // Apply expired axes and stops before spending time on a best-effort reply.
  if (manual) {
    const uint32_t now = millis();
    const int forward = -stickY.current(now);
    const int steer = stickX.current(now);
    drive((forward + steer) / 2, (forward - steer) / 2);
  }
  if (size > 0 && udp.beginPacket(udp.remoteIP(), udp.remotePort())) {
    udp.print("acknowledged\r\n");
    udp.endPacket();
  }
}
