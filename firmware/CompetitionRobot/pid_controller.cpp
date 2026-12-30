#include "pid_controller.h"

#include <Arduino.h>
#include <math.h>

#include "config.h"
#include "encoder.h"

int SpeedPid::compute(int demandPwm, float measuredRpm, float seconds) {
  if (demandPwm <= 0 || seconds <= 0) {
    *this = SpeedPid{};
    return 0;
  }
  const float targetRpm = demandPwm * cfg::maxRpm / cfg::pwmRange;
  const float error = targetRpm - measuredRpm;
  const float rate = sampled ? (measuredRpm - previousRpm) / seconds : 0.f;
  previousRpm = measuredRpm;
  sampled = true;
  const float base = demandPwm + cfg::kp * error - cfg::kd * rate;
  const float candidate = integral + cfg::ki * error * seconds;
  // At saturation only allow integration that drives the output back into range.
  if ((base + candidate <= cfg::maxPwm || error < 0) && (base + candidate >= 0 || error > 0)) {
    integral = constrain(candidate, -cfg::integralLimit, cfg::integralLimit);
  }
  return lroundf(constrain(base + integral, 0.f, float(cfg::maxPwm)));
}

namespace {
SpeedPid leftPid, rightPid;
Counts previousTicks;
uint32_t lastSampleMs;
WheelPwm targets, output;
}  // namespace

void pidReset() {
  leftPid = {};
  rightPid = {};
  previousTicks = encoderRead();
  lastSampleMs = millis();
  targets = output = {};
}

void pidSetTargets(int leftPwm, int rightPwm) {
  targets = {constrain(leftPwm, 0, cfg::maxPwm), constrain(rightPwm, 0, cfg::maxPwm)};
  // Keep a moving wheel powered if its partner finishes before the first sample.
  output = targets;
}

bool pidUpdate() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - lastSampleMs;
  if (elapsed < cfg::sampleMs) return false;
  const Counts ticks = encoderRead();
  const float seconds = elapsed / 1000.f;
  const float rpmPerTick = 60.f / (cfg::countsPerRev * seconds);
  output.left = leftPid.compute(targets.left,
                                labs(ticks.left - previousTicks.left) * rpmPerTick, seconds);
  output.right = rightPid.compute(
      targets.right, labs(ticks.right - previousTicks.right) * rpmPerTick, seconds);
  previousTicks = ticks;
  lastSampleMs = now;
  return true;
}

WheelPwm pidOutput() {
  return output;
}
