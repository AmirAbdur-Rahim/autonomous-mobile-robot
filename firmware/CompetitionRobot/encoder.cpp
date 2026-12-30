#include "encoder.h"

#include <Arduino.h>

#include "config.h"

namespace {
volatile long leftTicks = 0, rightTicks = 0;
void leftEdge() {
  leftTicks += digitalRead(cfg::leftPhase) ? cfg::leftEncoderSign : -cfg::leftEncoderSign;
}
void rightEdge() {
  rightTicks += digitalRead(cfg::rightPhase) ? cfg::rightEncoderSign : -cfg::rightEncoderSign;
}
}  // namespace

void encoderBegin() {
  const int pins[] = {cfg::leftSignal, cfg::leftPhase, cfg::rightSignal, cfg::rightPhase};
  for (int pin : pins) pinMode(pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(cfg::leftSignal), leftEdge, RISING);
  attachInterrupt(digitalPinToInterrupt(cfg::rightSignal), rightEdge, RISING);
}

void encoderZero() {
  noInterrupts();
  leftTicks = 0;
  rightTicks = 0;
  interrupts();
}

Counts encoderRead() {
  noInterrupts();
  Counts snapshot = {leftTicks, rightTicks};
  interrupts();
  return snapshot;
}
