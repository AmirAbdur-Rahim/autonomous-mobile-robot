# Design process

[Project overview](../README.md) · [Calculations](engineering-analysis.md) · [Test record](testing.md)

## Choosing a drive layout

The robot had to turn within a confined course, pass through a gate and carry objects up to a bin. The stepped ramp rewarded traction, while the gate required precise positioning. Two motors and a 15 in³ print allowance limited the mechanisms we could build.

We considered tracks for their continuous contact on the ramp. Fabricating and aligning the track system would have consumed much of the printing budget. Three omni wheels offered lateral alignment at the gate but raised concerns about grip and independent actuation. The first compromise was two driven wheels with a trailing caster. A caster simplified steering on the flat but could catch at a step.

We explored a [lightened wheel](images/prototyping/wheel-concept.jpeg) and considered a jagged perimeter for climbing. This concept predates the final drivetrain. The built robot used two driven wheels per side, with spur gears distributing torque from one motor. That preserved two independent control channels while putting drive at all four contact points.

## Trading reach for force

The opening button faced the robot. The second button faced upward. Reaching both with one long arm looked efficient until we checked the loads. For an assumed 5 N push at 200 mm, the button alone required 1 N·m. Including the arm weight raised the requirement to about 3.15 times the assumed servo torque. We considered shortening the lever, changing the linkage and using chassis motion to supply the push. The [static estimate](engineering-analysis.md#actuator-torque-analysis) concerns the early concept only.

## Prototyping the gripper

A front loader could gather several objects, but offered little control over individual deposits. A claw could lift an object clear of the board. The team initially hoped to transport two or three per cycle to reduce trips during the 90-second manual period. That was a goal, and the records give no verified payload count.

| Open cardboard mechanism | Closed cardboard mechanism |
|---|---|
| ![Open cardboard fingers and gears](images/prototyping/cardboard-open.jpeg) | ![Closed cardboard fingers and gears](images/prototyping/cardboard-closed.jpeg) |

The cardboard model let us check gate clearance, opening span and the chassis connection. Coupling the fingers with gears freed one of the two servos originally allocated to opening and closing. The simple fingers struggled to corral multiple objects and presented an awkward face for pressing the button. We explored an interleaved comb design so the fingers could form a broader pushing surface when closed.

The printed design used opposing arms with stacked contact pieces linked by rods. One servo drove both arms through meshing gears. We tested the [mechanism alone](images/prototyping/gripper-mechanism.jpg) and then [connected the servo](images/prototyping/gripper-bench.jpg). Smooth motion confirmed the gears aligned. Trials with actual objects exposed a different problem. Narrow PLA surfaces provided too little purchase. We increased contact area and added elastic bands to the fingers. The final photographs show details absent from the CAD views.

## Packaging and fabrication

The team modelled the chassis and mechanisms in Onshape. Laser-cut MDF provided flat mounting surfaces without using the printed volume allowance. Printed axle holders, gears and motor locks located the rotating parts. The team checked component fit, wire routing and clearance around the moving arm as subassemblies came together. We proposed placing the battery toward the rear to counterbalance the front-mounted arm.

[Early drive base with breadboard and wiring](images/prototyping/drive-base.png) · [Later assembly with lowered arm](images/cad/assembly-arm-lowered.png)

The [manufacturing records](../hardware/manufacturing/README.md) cover different sets of parts. Keeping individual part volumes proved useful when choosing which mechanisms to print. The incomplete entries limit any retrospective claim about total usage.

## Integrating motion and controls

Manual trials showed that both sides could drive and turn. Early autonomous trials sometimes lost the right side. Separately, the motors ran at different speeds for the same PWM value. Encoder feedback let us correct speed differences, and repeated course tests informed the travel thresholds. Wheel scrub meant a kinematic turn calculation alone could not determine the final pivot count.

The competition strategy prioritized opening the gate autonomously, then collecting objects under operator control, climbing the ramp and reaching the upper button. The team completed two of three final runs. See the [validation record](testing.md) for what the tests established.

## Attribution and records

Amir Abdur-Rahim, Utomobong Essien and Ayomide Ososami shared CAD, assembly, integration and testing. Amir and Utomobong collaborated on electronics, controller communication and autonomous navigation. Ayomide contributed to CAD, gripper refinements, chassis adjustments and documentation. Amir and Ayomide tracked manufacturing volumes. The [overview](../README.md#my-contributions) describes Amir's work in detail.

The project originated in Queen's University MREN 303 and was imported from the university GitLab repository. The first three design reports declared no generative AI use. The fourth has no explicit declaration. The fifth credited Claude (Anthropic) for writing and formatting assistance. Those statements apply to the original reports. This later portfolio consolidation and firmware refactor used OpenAI Codex.

The MREN 303 gamepad and Pico W examples supplied the basis for the UDP message format. The ultrasonic sketch credits Dejan Nedelkovski of How To Mechatronics. Third-party gripper and wheel references informed early concepts. The assembly views and prototype photographs document the team’s own work.
