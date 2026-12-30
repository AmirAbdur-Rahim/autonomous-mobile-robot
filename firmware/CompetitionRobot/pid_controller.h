#pragma once
struct SpeedPid {
  float integral = 0;
  float previousRpm = 0;
  bool sampled = false;
  int compute(int demandPwm, float measuredRpm, float seconds);
};

struct WheelPwm {
  int left, right;
};

void pidReset();
void pidSetTargets(int leftPwm, int rightPwm);
bool pidUpdate();
WheelPwm pidOutput();
