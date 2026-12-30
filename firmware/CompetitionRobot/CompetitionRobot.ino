// Post-competition reconstruction. Read ../README.md before applying power.
#include <Arduino.h>

#include "encoder.h"
#include "gripper.h"
#include "motor_driver.h"
#include "navigation.h"
#include "wireless.h"

static void consoleKey(int key) {
  switch (key) {
    case 's':
    case '!':
      stopDrive();
      break;
    case 'a':
      if (!manualActive()) runAuto();
      break;
    case 'm':
      startManual();
      break;
    case '?': {
      const Counts ticks = encoderRead();
      Serial.print("left right stage mode fault: ");
      Serial.print(ticks.left);
      Serial.print(" ");
      Serial.print(ticks.right);
      Serial.print(" ");
      Serial.print(routeStage());
      Serial.print(" ");
      Serial.print(manualActive() ? 5 : int(routeState()));
      Serial.print(" ");
      Serial.println(int(routeFault()));
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  motorBegin();
  encoderBegin();
  stopDrive();
  gripperBegin();
  wirelessBegin();
}

void loop() {
  if (Serial.available()) consoleKey(Serial.read());
  pollWireless();
  routeTick();
}
