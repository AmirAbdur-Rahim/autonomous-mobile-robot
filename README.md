# Autonomous Mobile Robot

Our three-person team at Queen's University built a four-wheel robot that drove around a wall and opened a gate autonomously. An operator then used a wireless gamepad to retrieve objects and drive up a stepped ramp.

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=flat-square&logo=python&logoColor=white)
![Raspberry Pi](https://img.shields.io/badge/Raspberry_Pi_Pico_W-A22846?style=flat-square&logo=raspberrypi&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=flat-square&logo=arduino&logoColor=white)
![Onshape](https://img.shields.io/badge/Onshape-1B5E9F?style=flat-square)
![PID Control](https://img.shields.io/badge/PID_Control-394150?style=flat-square)
[![Firmware tests workflow](https://img.shields.io/badge/CI-Firmware_tests-394150?style=flat-square&logo=githubactions)](.github/workflows/firmware-tests.yml)

<table>
  <tr>
    <td width="50%" align="center">
      <img src="docs/images/cad/cad-final-assembly.png"
           alt="Complete robot assembly designed in Onshape"
           width="100%">
    </td>
    <td width="50%" align="center">
      <img src="docs/images/physical/competition-grasp.jpg"
           alt="Physical robot gripping an object on the competition board"
           width="100%">
    </td>
  </tr>
  <tr>
    <td align="center"><em>Final CAD assembly</em></td>
    <td align="center"><em>Physical robot during object manipulation</em></td>
  </tr>
</table>

| Reported navigation accuracy | Course time | Successful final runs | Design rounds |
|:---:|:---:|:---:|:---:|
| Approximately ±3 cm | Under 2 minutes | 2 of 3 | 5 |

These results belong to the original competition robot. The [firmware in this repository](firmware/README.md) is a post-competition reconstruction that has yet to be tested on the robot.

## Project objectives

The course required two different kinds of precision. In the opening section, the robot had to reach a wall button from a known starting pose, activate the gate and clear the opening. After the handoff, the operator had to collect irregularly shaped objects, deposit them in a bin, climb the ramp and reach a second button on a horizontal platform.

We had two DC motors, three servos, up to two ultrasonic sensors and a 15 in³ printing allowance. The gate limited the width of the entire assembly, including the gripper. Those constraints shaped the drivetrain and the way we divided work between the actuators.

## My contributions

**Amir Abdur-Rahim**

- Designed the chassis, wheels and gripper with the team and modelled components in Onshape.
- Fabricated and assembled laser-cut MDF and FDM-printed PLA parts. Tracked printed volume as the design changed.
- Developed the embedded C/C++ PID speed controller and integrated optical encoder feedback for independent left and right speed correction.
- Co-developed the autonomous sequence with Utomobong Essien and calibrated travel distances and turns on the course.
- Wired and integrated the electronics, calibrated sensors and tested the drivetrain, gripper and complete robot with my teammates.

## System architecture

A Raspberry Pi Pico W controlled the motor driver and servos. Optical encoders supplied wheel motion feedback. In manual mode, a Python application translated gamepad events into UDP messages over Wi-Fi. We characterized HC-SR04 sensors separately. The surviving route uses encoder thresholds and elapsed time.

```mermaid
flowchart LR
    Pad[Gamepad] --> PC[Python sender]
    PC -->|UDP over Wi-Fi| Pico[Pico W]
    Pico -->|PWM and direction| Driver[Motor driver]
    Driver --> Motors[Two DC motors]
    Motors --> Wheels[Geared wheels]
    Wheels --> Encoders[Optical encoders]
    Encoders -->|Ticks| Pico
    Pico --> Servos[Three servos]
    Servos --> Gripper[Gripper and arm]
```

## Mechanical design

We laser-cut flat chassis panels and reserved the printing allowance for parts with more complex geometry. The lower structure held the axles and motors in alignment. The upper deck carried the controller, breadboard and wiring.

<p align="center">
  <img src="docs/images/cad/cad-exploded-assembly.png"
       alt="Exploded robot assembly showing the chassis, drivetrain, electronics and gripper"
       width="850">
</p>

### Chassis and drivetrain

Each motor drives two wheels on one side through spur gears. Driving the sides in opposite directions turns the robot in place. The four fixed wheels also scrub laterally during a pivot, so we calibrated turns on the course surface. Axle supports and motor restraints had to maintain gear engagement through changes in load.

<table>
  <tr>
    <td width="50%" align="center">
      <img src="docs/images/cad/cad-drivetrain.png"
           alt="Motor and spur gear drivetrain assembly"
           width="100%">
    </td>
    <td width="50%" align="center">
      <img src="docs/images/physical/robot-arm-lowered.jpg"
           alt="Physical robot showing the drivetrain and lowered arm"
           width="100%">
    </td>
  </tr>
  <tr>
    <td align="center"><em>Single-side drivetrain assembly</em></td>
    <td align="center"><em>Integrated physical drivetrain</em></td>
  </tr>
</table>

### Gripper and lift

Meshing gears let one servo move both fingers together. This left the remaining servos available to position the assembly. The first printed mechanism opened and closed smoothly, but objects slipped during pickup. We increased the contact area and added elastic bands where the fingers met the objects.

<table>
  <tr>
    <th width="50%">Open configuration</th>
    <th width="50%">Closed configuration</th>
  </tr>
  <tr>
    <td align="center">
      <img src="docs/images/cad/cad-gripper-open.png"
           alt="CAD model of the open gripper"
           width="100%">
    </td>
    <td align="center">
      <img src="docs/images/cad/cad-gripper-closed.png"
           alt="CAD model of the closed gripper"
           width="100%">
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="docs/images/physical/gripper-open.jpg"
           alt="Manufactured gripper in the open position"
           width="100%">
    </td>
    <td align="center">
      <img src="docs/images/physical/gripper-closed.jpg"
           alt="Manufactured gripper in the closed position"
           width="100%">
    </td>
  </tr>
</table>

[View the physical robot with the arm raised](docs/images/physical/robot-arm-raised.jpg)

## Embedded control and navigation

Equal PWM commands produced unequal motor speeds. The resulting drift made straight approaches inconsistent. I used encoder feedback to correct each side independently. We then calibrated the sequence of straight moves, pivots and an asymmetric approach.

The surviving competition code contains seven stages. Six use encoder thresholds and the last uses a timed drive. The exact gate contact pose and final controller tuning are missing from the archive.

The [reconstructed route](firmware/CompetitionRobot/navigation.cpp) checks each wheel independently and returns control to the main loop between updates. A wheel that reaches its target stops while the other finishes. If either side stops making progress, the controller stops the drive and reports a fault.

## Testing and validation

We tested the motors, servos, ultrasonic sensor and wireless commands before full course trials. Seven distance readings from 4 to 30 cm gave a mean absolute error of 0.57 cm. All four readings from 18 cm onward were 1 cm short. The test sketch truncates distances to whole centimetres, which limits what we can infer about sensor bias.

During integration, the right wheels sometimes stopped in autonomous mode even though manual driving worked. The team considered motor fit, gear engagement and software behaviour. The records do not isolate a single cause. The [test record](docs/testing.md) describes the observations and the limits of the final-run data.

## Engineering development

Across five design rounds we moved from a cardboard linkage and a three-wheel concept to a geared four-wheel chassis with a lifting gripper. The [design history](docs/design-process.md) follows the decisions behind that change, including why we ruled out tracks and how a grasp test changed the finger design.

## Firmware and reproduction

Start with the [firmware guide](firmware/README.md). Run the following checks from the repository root with a POSIX shell, a C++17 compiler and Python 3.

```sh
sh firmware/tests/run.sh
python3 -m unittest discover -s firmware/tests -p "test_*.py"
python3 .github/scripts/check_docs.py
```

For a board build, open [CompetitionRobot.ino](firmware/CompetitionRobot/CompetitionRobot.ino) in Arduino IDE with the Arduino-Pico core and select Raspberry Pi Pico W. Both actuator groups default to disabled. Verify the pin map, power distribution and direction conventions before enabling motion. The [bench sketches](tests/README.md) use separate wiring.

## Technical documentation

- [Engineering analysis](docs/engineering-analysis.md) covers torque estimates, power assumptions, encoder conversion and measured sensor error.
- [Hardware inventory](hardware/README.md) links the STL files, printing records and preliminary schematic.
- [Firmware and controls](firmware/README.md) describes the route, USB commands, gamepad mapping and test coverage.

## Future improvements

Log target speed, measured speed and PWM together to quantify tracking error. Repeat the same approach from several starting offsets to separate heading error from distance error. Measure how much load the gripper retains across different object shapes and contact materials.

## Team and acknowledgements

[Amir Abdur-Rahim](https://github.com/AmirAbdur-Rahim), Utomobong Essien and Ayomide Ososami built the robot together at Queen's University, Smith Engineering, for MREN 303, Mechatronics and Robotics Engineering, January to April 2026.

The communication work drew on course-provided examples. The [project record](docs/design-process.md#attribution-and-records) identifies the original disclosures, external references and later reconstruction.
