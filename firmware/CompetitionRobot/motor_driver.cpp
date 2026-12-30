#include "motor_driver.h"

#include <Arduino.h>

#include "config.h"

namespace {
int lastLeft = 0, lastRight = 0;

void setChannel(int pwmPin, int in1, int in2, int command) {
  analogWrite(pwmPin, 0);
  digitalWrite(in1, command < 0 ? HIGH : LOW);
  digitalWrite(in2, command > 0 ? HIGH : LOW);
  analogWrite(pwmPin, abs(command));
}

bool reverses(int previous, int next) {
  return (previous > 0 && next < 0) || (previous < 0 && next > 0);
}
}  // namespace

void motorBegin() {
  if (!cfg::driveEnabled) return;
  const int pins[] = {cfg::standby, cfg::leftPwm,  cfg::rightPwm, cfg::leftIn1,
                      cfg::leftIn2, cfg::rightIn1, cfg::rightIn2};
  for (int pin : pins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  analogWriteRange(cfg::pwmRange);
}

void motorStop() {
  if (!cfg::driveEnabled) return;
  digitalWrite(cfg::standby, LOW);
  analogWrite(cfg::leftPwm, 0);
  analogWrite(cfg::rightPwm, 0);
  lastLeft = lastRight = 0;
}

void drive(int leftPwm, int rightPwm) {
  if (!cfg::driveEnabled) return;
  // Bound before applying polarity or taking the magnitude, including INT_MIN.
  leftPwm = constrain(leftPwm, -cfg::maxPwm, cfg::maxPwm);
  rightPwm = constrain(rightPwm, -cfg::maxPwm, cfg::maxPwm);
  if (!leftPwm && !rightPwm) {
    if (lastLeft || lastRight) motorStop();
    return;
  }
  if (leftPwm == lastLeft && rightPwm == lastRight && digitalRead(cfg::standby)) return;
  // A PWM update can be buffered. Inhibit the bridge while switching polarity.
  if (reverses(lastLeft, leftPwm) || reverses(lastRight, rightPwm)) {
    digitalWrite(cfg::standby, LOW);
  }
  if (leftPwm != lastLeft) {
    setChannel(cfg::leftPwm, cfg::leftIn1, cfg::leftIn2, leftPwm * cfg::leftMotorSign);
  }
  if (rightPwm != lastRight) {
    setChannel(cfg::rightPwm, cfg::rightIn1, cfg::rightIn2, rightPwm * cfg::rightMotorSign);
  }
  lastLeft = leftPwm;
  lastRight = rightPwm;
  digitalWrite(cfg::standby, HIGH);
}
