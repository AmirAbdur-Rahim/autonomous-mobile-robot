#pragma once
struct Counts {
  long left, right;
};

void encoderBegin();
void encoderZero();
Counts encoderRead();
