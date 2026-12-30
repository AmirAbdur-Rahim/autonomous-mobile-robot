# Hardware

[Project overview](../README.md) · [Early schematic and GPIO evidence](electronics/README.md) · [Printing records](manufacturing/README.md)

## Mechanical architecture

The Onshape assembly places the drive motors and axle supports below a deck carrying the control electronics. Laser-cut MDF forms the main structure. FDM-printed PLA parts locate the shafts and motors, transmit torque and form the gripper. The physical build also uses fasteners, wiring and elastic contact elements.

[Chassis panels](../docs/images/cad/cad-chassis.png) · [Underside](../docs/images/cad/cad-underside.png) · [Exploded assembly](../docs/images/cad/cad-exploded-assembly.png)

Each DC motor drives a pair of wheels through spur gears. The wheel centres and motor location set the mesh. The inventory distinguishes the 15-tooth driver and two different 20-tooth exports. A single 15-to-20 mesh gives an ideal speed ratio of 15/20. The full motor-to-wheel ratio also depends on the motor gearbox and actual power path. Tooth counts alone cannot establish the encoder scale.

The [gripper assembly](../docs/images/cad/cad-gripper-exploded.png) uses opposing geared fingers driven by one servo. The arm changes height for pickup and deposit. The three-servo limit made mechanical coupling attractive. The early torque check considered an HS-422, but the surviving records do not establish every installed servo model, permissible travel or continuous load rating.

## Preliminary bill of materials

| Item | Quantity | Evidence and limits |
|---|---:|---|
| Raspberry Pi Pico W | 1 | Competition controller |
| DC drive motors | 2 | One per side, final motor and gearbox specifications unavailable |
| Wheels | 4 | Two per side with geared drive |
| Optical encoder channels for speed feedback | 2 | One measurement per side, counts per wheel revolution require calibration |
| Dual motor driver | 1 | TB6612FNG shown in the preliminary schematic, confirm fitted device |
| Servos | 3 | Team inventory, final pin assignments unverified |
| AA cells | 8 | Team overview, pack wiring and power rails unverified |
| HC-SR04 sensors | Up to 2 | Course allowance and bench testing, final installation uncertain |
| Breadboard, wiring, fasteners, MDF and printed PLA | Assorted | Assembly records and photographs |

The [preliminary power budget](../docs/engineering-analysis.md#electrical-system) also included a line follower. Its use on the final course is unconfirmed.

## Available manufacturing files

The seven [STL meshes](stl/) correspond to the parts in the workbook's Calculator tab. The two 20-tooth files are distinct.

- [Driven wheel, 20 teeth](stl/driven-wheel-spur-gear-20t.stl) and [wheel gear, 20 teeth](stl/wheel-spur-gear-20t.stl)
- [Driver gear, 15 teeth](stl/driver-spur-gear-15t.stl)
- [Gear axle holder](stl/gear-axle-holder.stl), [wheel axle holder](stl/wheel-axle-holder.stl) and [axle washer](stl/axle-washer.stl)
- [Motor lock](stl/motor-lock.stl)

The [CAD views](../docs/images/cad/) document the design. The archive lacks editable Onshape files, a complete set of gripper meshes and final chassis cutting files. Confirm scale and fit against actual hardware before manufacturing.
