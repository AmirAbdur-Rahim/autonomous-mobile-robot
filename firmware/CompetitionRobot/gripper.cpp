#include "gripper.h"

#include <Arduino.h>
#include <Servo.h>
#include <string.h>

#include "config.h"

namespace {
Servo jaw, lift, wrist;
}

void gripperBegin() {
  if (!cfg::servosEnabled) return;
  jaw.attach(cfg::jawPin);
  lift.attach(cfg::liftPin);
  wrist.attach(cfg::wristPin);
  jaw.write(cfg::neutral);
  lift.write(cfg::neutral);
  wrist.write(cfg::neutral);
}

void gripperCommand(const char* packet) {
  if (!cfg::servosEnabled) return;
  if (!strcmp(packet, "A Button Press"))
    jaw.write(cfg::jawClosed);
  else if (!strcmp(packet, "B Button Press"))
    jaw.write(cfg::jawOpen);
  else if (!strcmp(packet, "Y Button Press"))
    lift.write(cfg::liftHigh);
  else if (!strcmp(packet, "X Button Press"))
    lift.write(cfg::liftLow);
  else if (!strcmp(packet, "LB Button Press"))
    wrist.write(cfg::wristLow);
  else if (!strcmp(packet, "RB Button Press"))
    wrist.write(cfg::wristHigh);
}
