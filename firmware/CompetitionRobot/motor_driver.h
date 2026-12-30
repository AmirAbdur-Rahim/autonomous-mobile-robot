#pragma once
void motorBegin();
void motorStop();
// Positive commands mean travel toward the front of the chassis.
void drive(int leftPwm, int rightPwm);
