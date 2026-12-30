#include <Servo.h>
#include <WiFi.h>
#include <WiFiUdp.h>

#include <cassert>
#include <climits>
#include <cstdio>

#include "CompetitionRobot.ino"
#include "config.h"
#include "motor_driver.h"
#include "pid_controller.h"

static_assert(cfg::driveEnabled == EXPECT_DRIVE);
static_assert(cfg::servosEnabled == EXPECT_SERVOS);

void tick(int signal, int phase, int delta) {
  pins[phase] = delta > 0;
  for (int i = 0; i < abs(delta); ++i) isrs[signal]();
}

void advance(int left, int right, uint32_t ms) {
  tick(cfg::leftSignal, cfg::leftPhase, left);
  tick(cfg::rightSignal, cfg::rightPhase, right);
  nowMs += ms;
  loop();
}

void packet(const char* payload, int bytes = -1) {
  incoming = payload;
  packetBytes = bytes < 0 ? int(strlen(payload)) : bytes;
  const int previous = ackCount;
  loop();
  assert(ackCount == previous + int(canReply));
}

void stopped() {
  assert(!pins[cfg::standby] && !pins[cfg::leftPwm] && !pins[cfg::rightPwm]);
}

void checkDrive() {
  drive(INT_MAX, INT_MIN);
  assert(pins[cfg::leftPwm] == cfg::maxPwm && pins[cfg::rightPwm] == cfg::maxPwm);
  assert(pins[cfg::leftIn2] && pins[cfg::rightIn2]);
  const int rightWrites = writeCounts[cfg::rightPwm];
  onDigitalWrite = [](int pin, int) {
    if (pin == cfg::leftIn1 || pin == cfg::leftIn2) assert(!pins[cfg::standby]);
  };
  drive(-50, INT_MIN);
  onDigitalWrite = nullptr;
  assert(writeCounts[cfg::rightPwm] == rightWrites);
  assert(pins[cfg::leftIn1] && pins[cfg::leftPwm] == 50 && pins[cfg::standby]);
  drive(0, 0);
  stopped();
}

void checkPidAndEncoders() {
  SpeedPid pid;
  assert(pid.compute(100, 0, 0.05f) > 100);
  assert(pid.compute(100, 180, 0.05f) < 100);
  assert(pid.compute(0, 0, 0.05f) == 0);
  for (int i = 0; i < 500; ++i) assert(pid.compute(200, 0, 0.05f) == 200);
  assert(pid.integral == 0);
  for (int i = 0; i < 500; ++i) assert(pid.compute(1, 180, 0.05f) == 0);
  assert(pid.integral == 0);
  pid.compute(100, 10, 0.05f);
  assert(pid.integral > 0);
  assert(pid.compute(100, 10, 0) == 0 && pid.integral == 0);

  advance(4, -2, 0);
  assert(encoderRead().left == 4 && encoderRead().right == -2);
  advance(-5, 5, 0);
  assert(encoderRead().left == -1 && encoderRead().right == 3);
  encoderZero();
  assert(!encoderRead().left && !encoderRead().right);
  nowMs = UINT32_MAX - 25;
  pidReset();
  pidSetTargets(100, 100);
  advance(0, 45, cfg::sampleMs - 1);
  assert(!pidUpdate());
  ++nowMs;
  assert(pidUpdate() && pidOutput().left > pidOutput().right);
}

void checkFaults() {
  nowMs = UINT32_MAX - 300;
  consoleKey('a');
  advance(-1, 1, cfg::stallMs - 1);
  assert(routeState() == Route::moving);
  advance(0, 1, 1);
  assert(routeState() == Route::fault && routeFault() == Fault::leftStall);
  stopped();
  consoleKey('a');
  consoleKey('m');
  assert(routeState() == Route::fault && !manualActive());
  consoleKey('s');
  consoleKey('a');
  advance(10, 0, cfg::stallMs);
  assert(routeFault() == Fault::rightStall);
  stopped();
  consoleKey('s');
  consoleKey('a');
  for (int i = 0; i < 18; ++i) advance(1, 1, 500);
  assert(routeFault() == Fault::segmentTimeout);
  stopped();
  consoleKey('!');
}

void checkRoute() {
  nowMs = UINT32_MAX - 200;
  consoleKey('a');
  const int leftGoals[] = {869, 210, 263, -210, 817, -395};
  const int rightGoals[] = {869, -210, 263, 210, 1053, -395};
  for (int i = 0; i < 6; ++i) {
    assert(routeStage() == i + 1 && routeState() == Route::moving);
    assert(pins[cfg::leftIn2] == (leftGoals[i] > 0));
    assert(pins[cfg::rightIn1] == (rightGoals[i] > 0));
    const int lastTick = rightGoals[i] > 0 ? 1 : -1;
    advance(leftGoals[i], rightGoals[i] - lastTick, 10);
    assert(!pins[cfg::leftPwm] && pins[cfg::rightPwm]);
    advance(0, lastTick, 10);
    stopped();
    advance(0, 0, cfg::pauseMs - 1);
    assert(routeState() == Route::pause);
    advance(0, 0, 1);
  }
  assert(routeStage() == 7 && routeState() == Route::moving);
  for (int i = 0; i < 4; ++i) advance(1, 1, 500);
  advance(1, 1, 499);
  assert(pins[cfg::leftPwm] == 100 && pins[cfg::rightPwm] == 170);
  advance(1, 1, 1);
  stopped();
  assert(routeState() == Route::pause);
  advance(0, 0, cfg::pauseMs);
  assert(routeState() == Route::finished);
  consoleKey('s');
}

void checkManual() {
  nowMs = UINT32_MAX - 100;
  consoleKey('m');
  packet("L Stick Y Value -200");
  packet("A Button Press");
  packet("Y Button Press");
  packet("LB Button Press");
  if (cfg::servosEnabled) {
    assert(attachments == 3 && angles[cfg::jawPin] == cfg::jawClosed);
    assert(angles[cfg::liftPin] == cfg::liftHigh && angles[cfg::wristPin] == cfg::wristLow);
  } else {
    assert(!attachments && !servoWrites);
  }
  if (!cfg::driveEnabled) {
    stopped();
    assert(!motorWrites);
    packet("STOP");
    assert(!manualActive());
    return;
  }
  assert(pins[cfg::leftPwm] == 100 && pins[cfg::rightPwm] == 100);
  nowMs += 250;
  packet("L Stick Y Value -256");
  packet("L Stick Y Value 20x");
  packet("L Stick Y Value ");
  packet("L Stick Y Value  1");
  packet("L Stick Y Value -");
  packet("L Stick Y Value 99999999999999999999");
  packet("STOP\0junk", 9);
  packet("L Stick Y Value 00000000000000000000000000000000000000000000000000001");
  assert(manualActive() && pins[cfg::leftPwm] == 100);
  packet("L Stick X Value 40");
  assert(pins[cfg::leftPwm] == 120 && pins[cfg::rightPwm] == 80);
  advance(0, 0, 50);
  assert(pins[cfg::leftPwm] == 20 && pins[cfg::rightPwm] == 20);
  advance(0, 0, 250);
  stopped();
  packet("L Stick Y Value 19");
  stopped();
  packet("L Stick Y Value 255");
  assert(pins[cfg::leftPwm] == 127);
  const int jawBeforeStop = angles[cfg::jawPin];
  canReply = false;
  packet("STOP");
  canReply = true;
  stopped();
  assert(!manualActive() && angles[cfg::jawPin] == jawBeforeStop);
  packet("B Button Press");
  assert(angles[cfg::jawPin] == jawBeforeStop);
  consoleKey('a');
  packet("Back Press");
  stopped();
  consoleKey('a');
  packet("Start Press");
  stopped();
  consoleKey('a');
  consoleKey('!');
  stopped();
  consoleKey('m');
  packet("L Stick Y Value -200");
  WiFi.connected = false;
  loop();
  assert(!wirelessOnline() && !manualActive());
  stopped();
}

int main() {
  setup();
  stopped();
  assert(attachments == (cfg::servosEnabled ? 3 : 0));
  assert(servoWrites == attachments);
  checkPidAndEncoders();
  consoleKey('a');
  if (!cfg::driveEnabled) {
    assert(routeState() == Route::idle);
    drive(100, 100);
    stopped();
    assert(!motorWrites);
  } else {
    assert(routeState() == Route::moving);
    consoleKey('s');
    checkDrive();
    checkFaults();
    checkRoute();
  }
#ifdef TEST_OFFLINE
  consoleKey('m');
  assert(!wirelessOnline() && !manualActive());
  puts("PASS offline startup, PID and encoders");
#else
  assert(wirelessOnline());
  packet("L Stick Y Value -200");
  stopped();
  assert(!manualActive());
  checkManual();
  if (!cfg::driveEnabled) assert(!motorWrites);
  if (!cfg::servosEnabled) assert(!attachments && !servoWrites);
  printf("PASS UDP and output checks (drive=%d, servos=%d)\n", EXPECT_DRIVE, EXPECT_SERVOS);
#endif
}
