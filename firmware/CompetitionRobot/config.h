#pragma once
#include <stdint.h>

// Post-competition reconstruction. Confirm GPIO assignments and calibration on the robot.
namespace cfg {
constexpr bool driveEnabled = false;
constexpr bool servosEnabled = false;

constexpr int standby = 19;
constexpr int leftPwm = 20, leftIn1 = 18, leftIn2 = 17;
constexpr int rightPwm = 21, rightIn1 = 16, rightIn2 = 14;
constexpr int leftSignal = 28, leftPhase = 27, rightSignal = 12, rightPhase = 13;
constexpr int leftMotorSign = 1, rightMotorSign = -1;
constexpr int leftEncoderSign = 1, rightEncoderSign = 1;
constexpr int jawPin = 15, liftPin = 2, wristPin = 3;
constexpr int neutral = 90, jawOpen = 75, jawClosed = 105;
constexpr int liftLow = 80, liftHigh = 100, wristLow = 80, wristHigh = 100;

constexpr float countsPerRev = 341.2f, diameterCm = 8.25f, maxRpm = 180.f;
constexpr float kp = 0.35f, ki = 0.60f, kd = 0.002f, integralLimit = 100.f;
constexpr int pwmRange = 255, maxPwm = 200;
constexpr uint32_t sampleMs = 50, stallMs = 700, segmentLimitMs = 9000, pauseMs = 500;

constexpr uint16_t port = 8888;
constexpr uint32_t leaseMs = 300, connectTimeoutMs = 10000, connectPollMs = 50;
constexpr int stickDeadband = 20, stickLimit = 255;
}  // namespace cfg
