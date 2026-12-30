# Engineering Analysis

[← Return to project overview](../README.md)

The torque and power calculations use preliminary assumptions. The ultrasonic readings and competition outcomes come from the original project. Software observations distinguish the surviving competition fragments from the later reconstruction. Finite element analysis is excluded because the original results are unavailable.

## Contents

- [Mechanical Design](#mechanical-design)
- [Actuator Torque Analysis](#actuator-torque-analysis)
- [Drivetrain Analysis](#drivetrain-analysis)
- [Manufacturing Constraints](#manufacturing-constraints)
- [Electrical System](#electrical-system)
- [Closed-Loop Motor Control](#closed-loop-motor-control)
- [Encoder-Based Distance Estimation](#encoder-based-distance-estimation)
- [Ultrasonic Sensor Characterization](#ultrasonic-sensor-characterization)
- [System Validation](#system-validation)
- [Engineering Limitations](#engineering-limitations)

---

## Mechanical Design

### Design Requirements

The mechanical system was developed around the competition objectives
and the available hardware.

| Functional Requirement | Design Response |
|---|---|
| Independent steering | Differential drive |
| Object retrieval | Servo-actuated opposing gripper fingers |
| Object transportation | Adjustable manipulation assembly |
| Ramp traversal | Geared four-wheel drivetrain |
| Restricted gate clearance | Compact chassis geometry |
| Limited manufacturing volume | Combination of MDF and printed components |

### Chassis Geometry

The chassis was developed using Onshape and manufactured from
laser-cut MDF.

Flat structural components were used to provide mounting surfaces
for the drivetrain, electronics, battery pack and manipulation system.

<p align="center">
  <img src="images/cad/cad-chassis.png"
       alt="Laser-cut chassis components and mounting geometry"
       width="750">
</p>

<p align="center">
  <em>Chassis geometry and individual structural components.</em>
</p>

The use of laser-cut panels reduced the amount of printed material
required for the main structure, allowing more of the manufacturing
allowance to be allocated to custom mechanisms.

### Gripper Assembly

The gripper combines servo actuation, meshing gears, opposing
fingers and supporting linkages.

<p align="center">
  <img src="images/cad/cad-gripper-exploded.png"
       alt="Exploded servo-actuated gripper assembly"
       width="700">
</p>

<p align="center">
  <em>Exploded view of the gripper and actuator assembly.</em>
</p>

The gearing mechanically coordinates the opening and closing of
both fingers, reducing the number of independently controlled
actuators required for grasping.

---

## Actuator Torque Analysis

### Objective

Evaluate whether the available Hitec HS-422 servo could operate
an early proposed 200 mm arm and activate a competition button.

### Assumptions

| Parameter | Symbol | Value |
|---|---|---|
| Arm length | $L$ | 0.20 m |
| Arm mass | $m$ | 0.020 kg |
| Centre of mass distance | $r$ | 0.10 m |
| Gravitational acceleration | $g$ | 9.81 m/s² |
| Assumed button activation force | $F$ | 5 N |
| Assumed available servo torque | $\tau_s$ | 0.324 N·m |

The preliminary calculation assumes a horizontal arm, perpendicular
loading and negligible friction.

### Gravitational Torque

The weight acts at the assumed centre of mass.

$$
\tau_g = mgr
$$

$$
\tau_g = (0.020)(9.81)(0.10)
$$

$$
\tau_g = 0.01962\ \mathrm{N\,m}
$$

### Button Activation Torque

The button force acts at the end of the arm.

$$
\tau_b = FL
$$

$$
\tau_b = (5)(0.20)
$$

$$
\tau_b = 1.0\ \mathrm{N\,m}
$$

### Total Torque Requirement

Both loads are assumed to oppose the actuator in the same direction.

$$
\tau_{\mathrm{required}} = \tau_g + \tau_b
$$

$$
\tau_{\mathrm{required}} = 1.01962\ \mathrm{N\,m}
$$

Dividing the demand by the assumed available torque gives the load ratio.

$$
R = \frac{\tau_{\mathrm{required}}}{\tau_s}
$$

$$
R = \frac{1.01962}{0.324} \approx 3.15
$$

| Parameter | Result |
|---|---:|
| Required torque | 1.020 N·m |
| Assumed servo torque capacity | 0.324 N·m |
| Torque shortfall | 0.696 N·m |
| Required-to-available torque ratio | 3.15 |

### Design Implications

The initial direct-drive configuration required approximately
3.15 times the assumed available servo torque.

This identified a limitation in the proposed arm geometry before
manufacturing and motivated consideration of alternative mechanical
arrangements.

Four design changes could reduce the load on the servo.

- Reducing the effective moment arm.
- Introducing mechanical advantage through a linkage.
- Repositioning the actuator.
- Using drivetrain motion to provide the button activation force.

The calculation represents a preliminary static feasibility assessment.
Dynamic loading, linkage efficiency, servo operating voltage and
continuous torque capacity would need to be considered when validating
a final design.

---

## Drivetrain Analysis

### Mechanical Configuration

The final drivetrain uses two independently controlled DC motors.

Each motor transfers torque through a spur gear arrangement to a pair
of wheels on the corresponding side of the robot.

<p align="center">
  <img src="images/cad/cad-underside.png"
       alt="Underside of the robot showing both drivetrain assemblies"
       width="700">
</p>

<p align="center">
  <em>Underside view showing motor placement, gear engagement and axle supports.</em>
</p>

### Preliminary Torque Estimate

During initial concept development, a simplified calculation was
performed to estimate the torque demand associated with supporting
the robot's weight at the wheel radius.

The original concept assumed two driven wheels.

| Parameter | Value |
|---|---:|
| Assumed robot mass | 2.0 kg |
| Assumed wheel radius | 0.03 m |
| Driven wheels in preliminary model | 2 |
| Design factor | 2 |

The assumed mass sets the reference weight.

$$
F_g = mg
$$

$$
F_g = (2.0)(9.81) = 19.62\ \mathrm{N}
$$

The estimate applies the full weight tangentially at the wheel rim as a reference load.

$$
\tau_{\mathrm{reference}} = F_g r
$$

$$
\tau_{\mathrm{reference}} = (19.62)(0.03)
$$

$$
\tau_{\mathrm{reference}} = 0.5886\ \mathrm{N\,m}
$$

Each driven wheel carries half the reference load.

$$
\tau_{\mathrm{per\ wheel}} =
\frac{0.5886}{2}
= 0.2943\ \mathrm{N\,m}
$$

The preliminary design factor doubles this value.

$$
\tau_{\mathrm{design}} = 2(0.2943)
$$

$$
\tau_{\mathrm{design}} \approx 0.59\ \mathrm{N\,m}
$$

### Limitations of the Preliminary Model

The original calculation provided an early reference value for
concept selection.

The final robot used a different wheel configuration. Accurate
prediction of step traversal would also depend on the following factors.

- Step height and approach geometry.
- Effective wheel radius.
- Centre of mass location.
- Available traction.
- Gear reduction and transmission efficiency.
- Load transfer between front and rear wheels.
- Motor torque-speed characteristics.

The preliminary estimate therefore does not establish the final
robot's maximum climbing capability.

### Differential Drive Kinematics

The mean of the side speeds gives the ideal forward velocity.

$$
v = \frac{v_R + v_L}{2}
$$

The difference in side speeds determines the angular velocity.

$$
\omega = \frac{v_R - v_L}{B}
$$

- $v_R$ is the right-side linear velocity.
- $v_L$ is the left-side linear velocity.
- $B$ is the effective track width.

| Motion | Relationship |
|---|---|
| Straight forward | $v_R = v_L > 0$ |
| Straight reverse | $v_R = v_L < 0$ |
| Rotation in place | $v_R = -v_L \neq 0$ |
| Curved movement | $v_R \neq v_L$ and $v_R + v_L \neq 0$ |

The four-wheel configuration introduces additional effects from
lateral wheel slip during turning. Physical calibration was therefore
important when determining the movement parameters.

---

## Manufacturing Constraints

The competition imposed a maximum 3D-printing allowance of 15 in³.

The design combined laser-cut MDF and FDM-printed components to
manage the available material volume.

### Volume Allowance

Convert the allowance using the exact inch definition.

$$
1\ \mathrm{in} = 25.4\ \mathrm{mm}
$$

$$
V_{\mathrm{maximum}} = 15(25.4)^3
$$

$$
V_{\mathrm{maximum}} = 245806.44\ \mathrm{mm^3}
$$

### Recorded Manufacturing Volumes

The final design report repeated the following subtotal from Sheet1 of the printing workbook. The Calculator tab lists a different selection of drivetrain and mounting parts totalling 122,278.676 mm³. These records overlap.

| Component | Quantity | Recorded Volume (mm³) |
|---|---:|---:|
| Wheels | 4 | 16,574.88 |
| Wheel gears | 4 | 40,850.40 |
| Drive gears | 2 | 9,954.70 |
| Claw gears | 2 | 35,299.80 |
| Claw main components | 2 | 37,310.60 |
| Claw connectors | 2 | 10,258.16 |
| Servo mount | 1 | 12,427.90 |
| **Recorded subtotal** | | **162,676.44** |

The documented parts consume the following fraction of the allowance.

$$
\frac{162676.44}{245806.44}\times100
\approx 66.2\%
$$

Some components in the original manufacturing log have incomplete
volume entries. This percentage represents the documented subtotal
and should not be interpreted as the verified final material usage.

[View manufacturing files and printing records](../hardware/manufacturing/README.md)

---

## Electrical System

### Electrical Architecture

The robot integrates motor actuation, servo control, wireless
communication and sensor feedback through a Raspberry Pi Pico W.

<p align="center">
  <img src="../hardware/electronics/early-wiring-schematic.jpg"
       alt="Electrical schematic developed during hardware integration"
       width="850">
</p>

<p align="center">
  <em>Preliminary wiring during integration. See the electrical notes before using this diagram.</em>
</p>

### Preliminary Power Budget

An initial power budget was developed to estimate electrical demand
during component integration.

| Component | Quantity | Voltage | Estimated Current Per Unit | Combined Power |
|---|---:|---:|---:|---:|
| DC motor | 2 | 6 V | 0.13 A | 1.560 W |
| Servo motor | 3 | 4.8 V | 0.15 A | 2.160 W |
| Microcontroller supply | 1 | 4.8 V | 0.09 A | 0.432 W |
| Ultrasonic sensor | 2 | 4.8 V | 0.015 A | 0.144 W |
| Motor driver | 1 | 4.8 V | 1.2 A | 5.760 W |
| Line follower | 1 | 4.8 V | 0.075 A | 0.360 W |

These figures reproduce the preliminary component assumptions from
the electrical design notes. The listed voltages and currents
are historical design estimates and do not constitute a verified
final wiring specification.

Each row uses the component power relation multiplied by quantity.

$$
P = VI
$$

The rows sum to 10.416 W using the listed assumptions. Adding the currents gives 2.105 A. The original calculation divided 2.4 Ah by this sum to estimate 1.14 hours. That arithmetic mixes voltage rails, and the driver entry may include motor load. Neither total represents a measured battery demand.

### Battery Runtime Estimation

The preliminary design documentation used an assumed battery
capacity of 2.4 Ah.

An energy balance would relate pack capacity to average load.

$$
E_{\mathrm{battery}} \approx
V_{\mathrm{battery}}Q_{\mathrm{battery}}
$$

$$
t_{\mathrm{runtime}} =
\frac{E_{\mathrm{battery}}\eta}{P_{\mathrm{average}}}
$$

- $E_{\mathrm{battery}}$ is the available battery energy in Wh.
- $V_{\mathrm{battery}}$ is the nominal pack voltage.
- $Q_{\mathrm{battery}}$ is the pack capacity in Ah.
- $\eta$ is the effective conversion efficiency.
- $P_{\mathrm{average}}$ is the average load power in W.

Measure battery-side energy and average power over representative driving, gripping and idle periods before predicting runtime. The wiring record does not resolve how the eight cells supplied the individual loads.

---

## Closed-Loop Motor Control

### Problem Definition

Initial drivetrain testing revealed that identical PWM commands
produced unequal motor speeds.

Differences in motor response and mechanical loading caused the
robot to deviate from its intended trajectory during autonomous
movement.

Optical encoder feedback was used to measure motor response and
support independent correction of each drivetrain channel.

### Control Architecture

```mermaid
flowchart TD
    A[Target Motor Speed] --> B[Calculate Error]
    B --> C[PID Controller]
    C --> D[PWM Command]
    D --> E[Motor Driver]
    E --> F[DC Motor]
    F --> G[Optical Encoder]
    G --> H[Measured Speed]
    H -->|Feedback| B
```

### PID Control Law

The continuous-time controller combines three error terms.

$$
u(t) =
K_p e(t)
+ K_i \int_0^t e(\tau)\,d\tau
+ K_d \frac{de(t)}{dt}
$$

Error measures the gap between target and measured speed.

$$
e(t) = r(t) - y(t)
$$

| Variable | Description |
|---|---|
| $r(t)$ | Target motor speed |
| $y(t)$ | Measured motor speed |
| $e(t)$ | Motor speed error |
| $K_p$ | Proportional gain |
| $K_i$ | Integral gain |
| $K_d$ | Derivative gain |
| $u(t)$ | Controller output |

### Discrete-Time Implementation Principles

For an embedded controller operating at a fixed sampling interval,
one discrete PID formulation uses the following equations.

$$
e_k = r_k - y_k
$$

$$
I_k = I_{k-1} + e_k\Delta t
$$

$$
D_k = \frac{e_k-e_{k-1}}{\Delta t}
$$

$$
u_k = K_p e_k + K_i I_k + K_d D_k
$$

The individual controller terms contribute to the motor response
in different ways.

| Term | Function |
|---|---|
| Proportional | Responds to the current speed error |
| Integral | Compensates for accumulated error |
| Derivative | Responds to the rate of change of error |

### Post-competition implementation

The final competition gains and complete controller source are missing. The [reconstructed controller](../firmware/CompetitionRobot/pid_controller.cpp) uses PWM feedforward, derivative on measured speed and a bounded integral contribution. For each side, let $p$ be the nominal PWM magnitude, $\Delta n$ the signed tick change and $\Delta t$ the actual elapsed seconds.

$$
r_k = \frac{180p}{255}, \qquad y_k = \frac{60\lvert\Delta n\rvert}{341.2\Delta t}
$$

$$
u_k = p + K_p(r_k-y_k) + I_k - K_d\frac{y_k-y_{k-1}}{\Delta t}
$$

In this implementation, $I_k$ includes the integral gain. The controller evaluates a new sample after at least 50 ms. It suppresses integration that would drive the output further into saturation, limits the integral contribution to ±100 and clips PWM magnitude to 0 through 200. The first sample omits the derivative. Gains of 0.35, 0.60 and 0.002 are inherited reconstruction values. The PWM-to-speed relation and the gains require bench calibration.

---

## Encoder-Based Distance Estimation

### Distance Conversion

The autonomous navigation implementation uses encoder counts to
determine when individual movement stages should terminate.

The diameter sets the nominal circumference.

$$
C_{\mathrm{wheel}} = \pi D
$$

Divide the travel distance by the circumference to get revolutions.

$$
N_{\mathrm{rev}} = \frac{d}{\pi D}
$$

Multiplying by counts per revolution gives the target.

$$
N_{\mathrm{ticks}} =
\frac{d}{\pi D}C_{\mathrm{rev}}
$$

- $d$ is the desired travel distance.
- $D$ is the effective wheel diameter.
- $C_{\mathrm{rev}}$ is the effective encoder count per wheel revolution.

### Example Calculation

The available autonomous firmware contains the following parameters.

| Parameter | Value |
|---|---:|
| Nominal wheel diameter literal | 8.25 cm |
| Encoder conversion constant | 341.2 |
| Initial target distance | 66 cm |

The following calculation assumes 341.2 counts per wheel revolution and the nominal diameter. The reconstruction counts one rising signal edge per cycle. Verify that convention and the gearing before using the constant as a distance scale.

$$
N_{\mathrm{ticks}} =
\frac{66}{\pi(8.25)}(341.2)
$$

$$
N_{\mathrm{ticks}} \approx 869
$$

### Implementation Observation

The archived firmware stored the nominal diameter in an integer.

```cpp
int wheelDia = 8.25;
```

Conversion to an integer truncates the value to 8.

Using that truncated diameter increases the theoretical threshold.

$$
N_{\mathrm{ticks}} =
\frac{66}{\pi(8)}(341.2)
\approx 896
$$

| Wheel Diameter | Calculated Encoder Threshold |
|---|---:|
| 8.25 cm | 868.86 counts |
| 8.00 cm | 896.01 counts |

This produces a 3.125% difference in the calculated target count.

The competition navigation fragment used 341.2 counts per revolution. A separate PID header declared 360 and exposed a one-argument setpoint function, while the route called it with two arguments. The missing implementation prevents resolving which scale ran on the final robot.

The [reconstruction](../firmware/CompetitionRobot/config.h) retains 341.2 and uses a floating-point diameter of 8.25 cm. Its [route](../firmware/CompetitionRobot/navigation.cpp) rounds to the nearest whole count. In contrast, the archived direct comparison of an integer count with a fractional 896.01 threshold first succeeds at 897 counts. Both the encoder edge convention and the effective rolling diameter need physical verification. Empirical course adjustments may already have compensated for some of the truncation.

---

## Ultrasonic Sensor Characterization

### Objective

Evaluate the distance measurement performance of the HC-SR04
ultrasonic sensor across a range of known reference distances.

### Method

The sensor was positioned at known distances from a target. The test sketch uses 0.034 cm/µs (340 m/s) for the speed of sound.
The measured echo duration was converted into an estimated distance
using the assumed speed of sound.

$$
d = \frac{vt}{2}
$$

- $d$ is the estimated distance.
- $v$ is the assumed speed of sound.
- $t$ is the measured round-trip echo duration.

The factor of two accounts for transmission to the target and
reflection back to the receiver.

### Recorded Measurements

| Reference (cm) | Measured (cm) | Signed Error (cm) | Absolute Error (cm) |
|---:|---:|---:|---:|
| 4 | 4 | 0 | 0 |
| 10 | 10 | 0 | 0 |
| 13 | 13 | 0 | 0 |
| 18 | 17 | -1 | 1 |
| 22 | 21 | -1 | 1 |
| 25 | 24 | -1 | 1 |
| 30 | 29 | -1 | 1 |

### Mean Absolute Error

$$
\mathrm{MAE} =
\frac{1}{n}
\sum_{i=1}^{n}|x_i-\hat{x}_i|
$$

$$
\mathrm{MAE} =
\frac{0+0+0+1+1+1+1}{7}
$$

$$
\mathrm{MAE} \approx 0.57\ \mathrm{cm}
$$

### Root Mean Square Error

$$
\mathrm{RMSE} =
\sqrt{\frac{1}{n}
\sum_{i=1}^{n}(x_i-\hat{x}_i)^2}
$$

$$
\mathrm{RMSE} =
\sqrt{\frac{4}{7}}
\approx 0.76\ \mathrm{cm}
$$

### Results

| Metric | Result |
|---|---:|
| Recorded test points | 7 |
| Minimum reference distance | 4 cm |
| Maximum reference distance | 30 cm |
| Mean absolute error | 0.57 cm |
| Root mean square error | 0.76 cm |
| Maximum observed absolute error | 1 cm |

The sensor matched the reference distances at the three shortest
test points. At the four longer distances, the recorded values
consistently underestimated the reference by 1 cm.

The test sketch stores calculated distances as integers, which may
contribute to the observed under-reading.

Repeated measurements at each distance would be required to quantify
repeatability, measurement variance and systematic bias.

[View ultrasonic test implementation](../tests/ultrasonic/ultrasonic.ino)

---

## System Validation

### Component-Level Testing

Individual subsystems were tested before integration.

| Subsystem | Validation Objective |
|---|---|
| DC motors | Direction, PWM response and rotation |
| Servo motors | Operating range and mechanical clearance |
| Optical encoders | Rotational feedback |
| Ultrasonic sensors | Distance measurement |
| Wireless communication | Command transmission and reception |
| Gripper | Object retention and release |

### Gripper Development

The [prototype sequence](design-process.md#prototyping-the-gripper) shows the progression from cardboard to geared fingers. During integration the team found that smooth motion alone did not ensure retention. The built gripper incorporated elastic contact elements. No force data survives.

### Competition Performance

| Metric | Reported Result |
|---|---|
| Approximate navigation accuracy | ±3 cm |
| Course completion time | Under 2 minutes |
| Successful final runs | 2 of 3 |

These results cover the original robot. The initial approach and gate activation were autonomous. Object manipulation and subsequent ramp traversal were manual.
A larger sample of controlled trials would be required to establish
statistical reliability and positioning repeatability.

---

## Engineering Limitations

Several opportunities for further development were identified
through testing and subsequent review of the archived implementation.

### Navigation

The autonomous routine relies on calibrated movement sequences
and a known course layout. Wheel slip, starting position variations
and changes in surface conditions can introduce positioning errors.

### Firmware Reliability

The surviving competition route used blocking loops. The post-competition [firmware](../firmware/README.md) adds cooperative states, progress checks, segment timeouts and stop commands. Its stall detector measures the absence of new signed progress, which can also indicate a disconnected encoder or reversed polarity. It cannot identify the cause or detect every mechanical failure.

### Control System Validation

Recording time-series data for target speed, measured speed, PWM
output and encoder position would allow us to evaluate the following measures.

- Rise time.
- Settling time.
- Steady-state error.
- Overshoot.
- Motor synchronization.
- Open-loop and closed-loop performance.

### Mechanical Validation

Further mechanical tests could quantify the following properties.

- Maximum payload.
- Gripper retention force.
- Maximum traversable step height.
- Drivetrain efficiency.
- Structural deformation under load.

---

## Related records

[Design process](design-process.md) · [Test record](testing.md) · [Electrical notes](../hardware/electronics/README.md) · [Project overview](../README.md)
