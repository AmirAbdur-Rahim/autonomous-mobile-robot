#include "navigation.h"

#include <Arduino.h>
#include <math.h>

#include "config.h"
#include "encoder.h"
#include "motor_driver.h"
#include "pid_controller.h"

namespace {
struct Segment {
  int leftPwm, rightPwm;
  long leftGoal, rightGoal;
  uint32_t durationMs;  // Nonzero selects timed open-loop drive.
};

long distanceTicks(float cm) {
  return lroundf(cm * cfg::countsPerRev / (PI * cfg::diameterCm));
}

// Reconstructed route. Signed PWM selects direction, tick goals are magnitudes.
const Segment segments[] = {
    {150, 150, distanceTicks(66), distanceTicks(66), 0},
    {150, -150, 210, 210, 0},
    {100, 100, distanceTicks(20), distanceTicks(20), 0},
    {-150, 150, 210, 210, 0},
    {111, 190, distanceTicks(80 / 1.289f), distanceTicks(80), 0},
    {-100, -100, distanceTicks(30), distanceTicks(30), 0},
    {100, 170, 0, 0, 2500},
};

struct Progress {
  uint32_t lastAdvanceMs;
  long furthest = 0;
  bool done = false;

  void observe(long ticks, int demand, long goal, uint32_t now) {
    const long travelled = demand < 0 ? -ticks : ticks;
    if (travelled > furthest) {
      furthest = travelled;
      lastAdvanceMs = now;
    }
    done = goal > 0 && furthest >= goal;
  }

  bool stalled(uint32_t now) const { return !done && now - lastAdvanceMs >= cfg::stallMs; }

  int command(int demand, int magnitude) const {
    return done ? 0 : (demand < 0 ? -magnitude : magnitude);
  }
};

Progress left, right;
Route state = Route::idle;
Fault fault = Fault::none;
unsigned segmentIndex = 0;
uint32_t stateStartMs;

void stopAs(Route next, Fault reason = Fault::none) {
  motorStop();
  pidReset();
  state = next;
  fault = reason;
  stateStartMs = millis();
}

void beginSegment() {
  encoderZero();
  pidReset();
  stateStartMs = millis();
  left = right = Progress{stateStartMs};
  state = Route::moving;
  const Segment& segment = segments[segmentIndex];
  pidSetTargets(abs(segment.leftPwm), abs(segment.rightPwm));
  drive(segment.leftPwm, segment.rightPwm);
}
}  // namespace

Route routeState() {
  return state;
}
Fault routeFault() {
  return fault;
}
int routeStage() {
  return int(segmentIndex) + 1;
}
void routeCancel() {
  stopAs(Route::idle);
}

void runAuto() {
  if (!cfg::driveEnabled || state != Route::idle) return;
  segmentIndex = 0;
  beginSegment();
}

void routeTick() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - stateStartMs;
  if (state == Route::pause && elapsed >= cfg::pauseMs) {
    if (segmentIndex + 1 == sizeof(segments) / sizeof(segments[0])) {
      stopAs(Route::finished);
    } else {
      ++segmentIndex;
      beginSegment();
    }
    return;
  }
  if (state != Route::moving) return;

  const Segment& segment = segments[segmentIndex];
  const Counts ticks = encoderRead();
  left.observe(ticks.left, segment.leftPwm, segment.leftGoal, now);
  right.observe(ticks.right, segment.rightPwm, segment.rightGoal, now);

  if (elapsed >= cfg::segmentLimitMs) return stopAs(Route::fault, Fault::segmentTimeout);
  if (left.stalled(now)) return stopAs(Route::fault, Fault::leftStall);
  if (right.stalled(now)) return stopAs(Route::fault, Fault::rightStall);
  if ((segment.durationMs && elapsed >= segment.durationMs) || (left.done && right.done)) {
    return stopAs(Route::pause);
  }
  if (segment.durationMs) return;
  if (pidUpdate() || left.done || right.done) {
    const WheelPwm pwm = pidOutput();
    drive(left.command(segment.leftPwm, pwm.left), right.command(segment.rightPwm, pwm.right));
  }
}
