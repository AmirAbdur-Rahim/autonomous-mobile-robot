# Electrical integration

[Hardware overview](../README.md) · [Reconstructed pin definitions](../../firmware/CompetitionRobot/config.h)

![Preliminary Pico W wiring with a motor driver, servo and ultrasonic sensor](early-wiring-schematic.jpg)

This preliminary diagram labels a Pico W, a TB6612FNG, a motor, a Hitec servo, an ultrasonic sensor and two 10 kΩ resistors. It also shows a 4.8 V source and a line follower symbol. It omits connections needed for the complete four-wheel robot. Do not wire the final assembly from this image alone.

## Reconstructed GPIO allocation

Numbers are GPIO identifiers. Channel A is assumed left and channel B right.

| Function | GPIO | Source |
|---|---|---|
| Left / right PWM | 20 / 21 | Surviving navigation comments |
| Left encoder signal / phase | 28 / 27 | Surviving navigation comments |
| Right encoder signal / phase | 12 / 13 | Surviving navigation comments |
| Standby, left IN1, left IN2 | 19, 18, 17 | Single-motor bench sketch |
| Right IN1, right IN2 | 16, 14 | Reconstruction |
| Jaw, lift, wrist | 15, 2, 3 | Reconstructed roles and assignments |

The [motor test](../../tests/motor/motor.ino) uses GP16 for PWM. The [ultrasonic test](../../tests/ultrasonic/ultrasonic.ino) uses GP20 for trigger and GP22 for echo. Both overlap the integrated pin plan. Use separate setups. Confirm the board, motor driver truth table, standby bias, signal levels, supply routing and common ground before connecting actuator power.

The original course communication example estimated charge from a four-cell voltage divider. The team overview lists eight AA cells. The final pack topology, divider calibration, regulator arrangement and peak current are unknown. The reconstruction leaves battery telemetry out.
