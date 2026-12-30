# Testing and validation

[Project overview](../README.md) · [Bench sketches](../tests/README.md) · [Host test suite](../firmware/tests/checks.cpp)

## Physical tests during development

**Drive and steering.** We exercised one motor in forward, stop and reverse before testing the complete drivetrain. Identical PWM inputs produced different speeds. Encoder feedback and independent speed corrections addressed the resulting drift. We adjusted the movements on the course, where pivoting also introduced wheel scrub. No synchronized traces of demand, PWM and speed survive, so the improvement cannot be expressed as a percentage or settling time.

**Ultrasonic ranging.** We compared the HC-SR04 reading with seven reference distances between 4 and 30 cm. The first three readings matched the references. The other four were each 1 cm short. The [raw readings and error calculations](engineering-analysis.md#ultrasonic-sensor-characterization) give 0.57 cm mean absolute error and 0.76 cm root mean square error. The sketch truncates to integer centimetres. One value per distance cannot distinguish quantization from sensor bias or establish repeatability.

**Servos and grasp.** The unloaded motion test checked commanded travel. With the servo mounted, the fingers closed together without obvious misalignment. An early bench assessment described adequate grip, but later pickup trials exposed slipping. Enlarging the contact patches and adding elastic bands addressed the observed failure mode. There is no recorded force measurement or payload limit.

**Wireless and electrical integration.** Manual trials exercised gamepad commands over Wi-Fi and UDP with the motors installed. The team identified battery depletion and loose connections as operational risks. The course example read a divided battery voltage, but its assumed pack arrangement does not establish the wiring or state of charge of the finished robot.

## A failure that appeared only in autonomous mode

During early integrated runs the right wheels could stop during the autonomous sequence. The same assembly drove and turned under manual control. The team considered motor seating and gear fit alongside a software fault. Manual success made the mode difference worth investigating but did not rule out intermittent mechanical or electrical trouble.

The surviving route waited in blocking loops. Its first movement checked only the second encoder. Other stages could keep driving a wheel after it reached its goal while waiting for the opposite side. These are code observations. The record does not establish that either caused the right-side stoppage.

A useful repeat test would record both signed counts, driver commands and supply voltage during the same move under manual and automatic control. A commanded wheel with no encoder progress calls for checking motion and encoder signals separately. Losing the command first would point toward the control path.

## Competition outcomes

| Original robot | Reported outcome |
|---|---|
| Navigation accuracy | Approximately ±3 cm |
| Course completion | Under two minutes |
| Final runs | Two successful runs in three attempts |

The opening approach and gate activation were autonomous. The operator handled object manipulation and subsequent ramp traversal. The elapsed time covers the combined course. The positioning figure is a team estimate without a recorded error distribution. Three attempts provide too little evidence for a reliability estimate.

## Post-competition software checks

Run `sh firmware/tests/run.sh` from the repository root. The runner compiles the sketch and modules against host stubs in a temporary directory. Assertions cover both encoder directions, per-wheel PID responses and saturation, fault handling, route transitions, timer rollover, malformed datagrams, command expiry, stops and output lockouts. The [Python tests](../firmware/tests/test_gamepad_controller.py) use mock controllers and sockets to check device selection, trigger release, disconnects, stop commands and network errors. Injected edges and packets are test inputs. They provide no new robot performance measurements.

The [Pico W build](../firmware/README.md#build-and-check) checks the actual core and library interfaces separately. Neither check exercises the physical radio, loaded motors, sensor wiring, stopping distance or servo travel. Future bench work should verify these before any course trial.
