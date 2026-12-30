# Component bench tests

These standalone MREN 303 sketches run directly on a Pico W and start on boot. They bypass the [integrated firmware's output lockouts](../firmware/README.md). Disconnect the robot's normal wiring, check the test pinout and keep a separate actuator power cutoff available. Verify one sketch at a time with Arduino-Pico and the Raspberry Pi Pico W board selected.

## [DC motor](motor/motor.ino)

Use a single DC motor and a compatible driver with standby on GP19, direction inputs on GP18 and GP17, and PWM on GP16. Secure the motor with the wheel clear. The loop commands forward, stop, reverse and stop for three seconds each at PWM 100 of 255 during motion. Check direction and driver response. This sketch has no encoder feedback or stall protection.

## [Servo](servo/servo.ino)

Use an unloaded servo with a compatible supply and signal on GP2. The sketch attaches with 600 and 2500 µs pulse endpoints, commands 0° and cycles through 90°, 180°, 90° and 0° at 700 ms intervals. Verify the permitted pulse range for the individual servo before running. These are command values. Do not assume that the assembled arm can travel this far.

## [Ultrasonic sensor](ultrasonic/ultrasonic.ino)

Use an HC-SR04, flat target and distance reference. Confirm echo voltage compatibility and use appropriate level conversion before connecting GP22. GP20 supplies the trigger. Read the serial monitor at 9600 baud. The sketch sends a 10 µs pulse and truncates the converted echo time to integer centimetres. A timeout can print zero. Record missing echoes separately.

The sketch retains the original credit to [Dejan Nedelkovski, How To Mechatronics](https://howtomechatronics.com/tutorials/arduino/ultrasonic-sensor-hc-sr04/). See the [seven recorded measurements](../docs/engineering-analysis.md#ultrasonic-sensor-characterization).

## Build without uploading

```sh
arduino-cli compile --fqbn rp2040:rp2040:rpipicow tests/motor
arduino-cli compile --fqbn rp2040:rp2040:rpipicow tests/servo
arduino-cli compile --fqbn rp2040:rp2040:rpipicow tests/ultrasonic
```

For automated checks without devices, use the [host test runner](../firmware/tests/run.sh).
