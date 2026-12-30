#pragma once
#include <stdint.h>
#include <string.h>

inline const char* incoming = nullptr;
inline int packetBytes = 0;
inline int ackCount = 0;
inline bool canReply = true;

struct WiFiUDP {
  int begin(int) { return 1; }
  int parsePacket() { return packetBytes; }
  int read(uint8_t* buffer, size_t limit) {
    size_t bytes = packetBytes;
    if (bytes > limit) bytes = limit;
    memcpy(buffer, incoming, bytes);
    packetBytes = 0;
    return int(bytes);
  }
  int remoteIP() { return 0; }
  int remotePort() { return 0; }
  int beginPacket(int, int) { return canReply; }
  void print(const char*) {}
  void endPacket() { ++ackCount; }
};
