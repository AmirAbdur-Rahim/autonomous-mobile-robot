# CompetitionRobot firmware

**Post-competition reconstruction for Raspberry Pi Pico W.** The team’s competition program survives only in fragments. This implementation draws on the route, component tests and MREN 303 communication examples preserved by the team. The [competition results](../docs/testing.md#competition-outcomes) belong to the original hardware and software. The reconstruction has no physical validation.

## Build and check

Keep [CompetitionRobot.ino](CompetitionRobot/CompetitionRobot.ino) in its matching sketch folder. Use Earle Philhower’s Arduino-Pico board package with **Raspberry Pi Pico W** selected and the core's Servo, WiFi and WiFiUdp libraries. The board build uses Arduino CLI 1.4.1 and Arduino-Pico 5.5.1. If the board package is missing, add the [official package index](https://arduino-pico.readthedocs.io/en/latest/install.html) and install the core once.

```sh
arduino-cli config add board_manager.additional_urls https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
arduino-cli core update-index
arduino-cli core install rp2040:rp2040@5.5.1
```

Open the sketch and select Verify, or run these commands from the repository root.

```sh
arduino-cli compile --fqbn rp2040:rp2040:rpipicow firmware/CompetitionRobot
sh firmware/tests/run.sh
python3 -m py_compile firmware/gamepad_controller.py firmware/tests/test_gamepad_controller.py
python3 -m unittest discover -s firmware/tests -p "test_*.py" -v
python3 .github/scripts/check_docs.py
```

The Arduino command builds without uploading. The sketch works offline with no secrets file. For Wi-Fi, copy [secrets.h.example](CompetitionRobot/secrets.h.example) to `firmware/CompetitionRobot/secrets.h` locally and fill both fields. Keep that ignored file and any resulting binaries private. The board prints its address over USB after connecting. Restart after a dropped link.

The host runner needs a POSIX shell, sed, mktemp and a C++17 compiler (g++ by default, or set `CXX` to a compiler executable). It copies the sketch and modules into a temporary directory, excluding local credentials. Only host builds include [the stubs](tests/stubs/). The runner checks offline startup and all four combinations of drive and servo lockouts with a stub radio. [GitHub Actions](../.github/workflows/firmware-tests.yml) runs these checks, the Python tests and the link checker. A separate job compiles the production sketch and all three bench sketches for Pico W. The Python checks use only the standard library.

## Hardware bring-up

Both actuator groups are disabled in [config.h](CompetitionRobot/config.h). A disabled group skips output initialization and writes. This does not force external hardware into a safe electrical state. Keep actuator power disconnected during inspection and provide a separate physical cutoff.

1. Check the [GPIO evidence and conflicts](../hardware/electronics/README.md). Confirm supply rails, grounds, input levels, driver standby behaviour and polarity. The isolated [component sketches](../tests/README.md) use different pin assignments.
2. With outputs disabled, rotate each wheel by hand. Use `?` at 115200 baud to check counts. Confirm both increase forward. Measure effective counts per wheel turn, loaded diameter and gearing. Motor signs and encoder signs are independent.
3. Verify driver direction and PWM range with wheels raised and servos disconnected. Enable only `driveEnabled` after electrical verification. Start with reduced output limits and short commands. Check stops and direction before tuning either speed loop.
4. Check each servo unloaded. Verify that 90° is an acceptable startup command, then establish joint limits and linkage clearance before setting `servosEnabled`. Drive stops leave the last servo position commanded.
5. Verify individual movements on a clear test stand before running the route. There is no obstacle detection, wall sensing or automatic gripper sequence.

## Commands and handoff

| USB key | Action |
|---|---|
| `?` | Print signed left and right ticks, stage, mode and fault code |
| `a` | Start autonomous motion from idle if the drive is enabled |
| `m` | Arm manual control from idle with Wi-Fi and UDP active |
| `s` or `!` | Stop drive, clear manual commands and return to idle |

Modes 0 through 5 are idle, moving, pause, finished, fault and manual. Faults 0 through 3 mean none, segment timeout, left stall and right stall. After completion or a fault, inspect the cause and send `s` before selecting another mode. Autonomous motion can run offline. Loss of Wi-Fi stops manual drive only.

### Gamepad

For the live sender, use Python 3.12 with pygame 2.6.1 and an Xbox-style controller. On a trusted isolated network, replace `BOARD_IP` with the address reported by the board.

```sh
python3 -m pip install -r firmware/requirements.txt
python3 firmware/gamepad_controller.py BOARD_IP
```

Confirm the layout and idle trigger value before connecting actuators. The [sender](gamepad_controller.py) selects the first controller at startup and filters button and disconnect events by its [pygame instance ID](https://www.pygame.org/docs/ref/joystick.html). It requires at least six axes and eight buttons. Those counts cannot establish the physical mapping.

The sender targets 20 Hz. Release the right trigger after startup, then hold it above 0.5 on axis 5 to drive. Releasing it sends zeros on both axes. Left-stick Y sets travel and X sets steering. Buttons A/B close/open the jaw, Y/X raise/lower the lift and LB/RB select wrist positions. These buttons work without the trigger. Buttons 6 or 7 exit the sender and request a stop.

Disconnecting the selected controller, pressing Ctrl+C or encountering a socket error ends the session. The sender attempts three stop packets before closing a connected socket. A silent network outage can go undetected by UDP. The board expires stale axes but stays in manual mode, so use the USB stop to disarm before reconnecting.

[Wireless control](CompetitionRobot/wireless.cpp) accepts one ASCII command per UDP datagram on port 8888. Axis messages use `L Stick X Value ` or `L Stick Y Value ` followed by a decimal integer from -255 to 255. Magnitudes below 20 become zero. The mixer sends half the sum and half the difference of forward and steering commands. Each axis returns to zero independently after 300 ms without a valid update. One live axis can still move the robot.

Only USB can arm a mode. UDP is unauthenticated. Any reachable sender can issue commands while armed. `STOP`, `Start Press` and `Back Press` cancel either mode. Replies acknowledge receipt only. Datagram delivery and stop timing are not guaranteed. The timeout depends on the main loop continuing to run. [Gripper control](CompetitionRobot/gripper.cpp) holds position on a drive stop.

## Reconstructed route

| Stage | Motion | Left / right target | Signed nominal PWM |
|---|---|---|---|
| 1 | Forward | 66 / 66 cm | +150 / +150 |
| 2 | Pivot | 210 / 210 ticks | +150 / -150 |
| 3 | Forward | 20 / 20 cm | +100 / +100 |
| 4 | Opposite pivot | 210 / 210 ticks | -150 / +150 |
| 5 | Arc | (80 / 1.289) cm / 80 cm | +111 / +190 |
| 6 | Reverse | 30 / 30 cm | -100 / -100 |
| 7 | Timed approach | 2500 ms | +100 / +170 |

[Navigation](CompetitionRobot/navigation.cpp) uses a cooperative state machine. The first six segments stop each wheel at its signed target. Stage 7 drives open loop with progress monitoring. Each segment ends with a 500 ms pause. An unfinished side without new progress for 700 ms or a segment lasting 9000 ms stops the drive. These checks apply to autonomous motion. Manual drive uses command expiry.

Stage 4 direction is inferred because the original spin helper is missing. The exact button contact pose is unknown. The reconstruction retains the 8.25 cm diameter without the original integer truncation. The 341.2 count conversion, 180 RPM reference and inherited gains require calibration.

[Encoder interrupts](CompetitionRobot/encoder.cpp) sample phase on each rising signal edge. The [speed controllers](CompetitionRobot/pid_controller.cpp) use actual elapsed time, feedforward, conditional integration and derivative on measurement. The [motor driver](CompetitionRobot/motor_driver.cpp) limits each PWM magnitude to 200 before applying mounting signs. On a direct reversal it drops the shared standby signal while changing the direction pins. Verify that transition under load, including its effect on the other motor. The code provides no calibrated braking interval. See the [control equations](../docs/engineering-analysis.md#closed-loop-motor-control) and [encoder calculation](../docs/engineering-analysis.md#encoder-based-distance-estimation).

Battery telemetry, line following and ultrasonic navigation are outside the reconstruction. Host tests cannot establish wireless latency, stopping distance, mechanical clearance or real controller performance.
