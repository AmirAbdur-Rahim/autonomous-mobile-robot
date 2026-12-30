#pragma once
inline int angles[32] = {};
inline int attachments = 0;
inline int servoWrites = 0;

struct Servo {
  int pin = 0;
  void attach(int output) {
    pin = output;
    ++attachments;
  }
  void write(int angle) {
    angles[pin] = angle;
    ++servoWrites;
  }
};
