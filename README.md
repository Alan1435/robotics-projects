# Robotics Projects

Five small robots and actuators we designed, 3D-printed, wired and programmed in COMP 353 (Robotics) at Wesleyan University, Spring 2025. Built by **Alan Zhang** and **Yamani Mpofu**.

![An eight-motor robot uses its arm to push itself onto a box, then drives off the other side](images/final_climb.gif)

*The final robot climbing a box and a stack of books (3x speed).*

| Project | What it does | Code |
|---|---|---|
| [Climbing robot with an arm](#1-climbing-robot-with-an-arm-final-project) | Detects an obstacle, then uses a two-joint arm to push itself up and over | [FinalClimber](FinalClimber/FinalClimber.ino) |
| [Clambering robot](#2-clambering-robot) | Crosses piles of wood on spinning legs | |
| [Drawing arm](#3-drawing-arm) | Draws from (x, y) points using inverse kinematics | [DrawingRobot](DrawingRobot/DrawingRobot.ino) |
| [Mapping robot](#4-mapping-robot) | Measures distance with a homemade wheel encoder | [MappingRobot](MappingRobot/MappingRobot.ino) |
| [Soft actuators](#5-soft-actuators) | Bend or contract when filled with air | |

## 1. Climbing robot with an arm (final project)

Our earlier robot could cross low obstacles but not a vertical step. This one has eight motors: four drive the body, two move the arm, and two spin wheels at the end of the arm.

1. The front legs hook onto the obstacle while the body drives forward.
2. A proximity sensor on the arm (VCNL4040, over I2C) detects the obstacle.
3. The arm unfolds behind the robot and pushes down, lifting the back.
4. The arm wheels help push the body up and forward, and then the arm folds away.

| Arm tucked | Arm extended |
|---|---|
| ![Robot with its arm folded on top](images/final_arm_tucked.jpg) | ![Robot with its arm stretched out behind it](images/final_arm_extended.jpg) |

**What we changed:** our first arm had a wheel on only one side, which made the robot unstable. The second version is centered and holds two wheel motors. We also added a support beam and braces to the chassis.

| Arm | Chassis |
|---|---|
| ![CAD render of the two arm links and wheels](images/final_arm_cad.png) | ![CAD render of the braced chassis](images/final_chassis_cad.png) |

**Limitation:** once the sensor triggers, the arm follows fixed timings, so it is tuned to a certain height. Next we would have the sensor sweep upward to find the top of the obstacle, and set the arm angles from that.

## 2. Clambering robot

A four-motor robot with legs instead of wheels.

| Hooked legs | Curved front legs with silicone treads |
|---|---|
| ![Robot with hooked legs climbing over wood beams](images/climb_v1.gif) | ![Robot with curved front legs crossing wood beams](images/climb_final.gif) |

- **Version 1:** hooked legs meant to grab the edge of an obstacle. On our first chassis they were too close together and hit each other.
- **Final version:** large curved front legs that roll up onto obstacles, a longer chassis, and wider spacing for stability. We kept the hooked legs on the back.
- **Grip:** we cast silicone treads in a 3D-printed mold. Hot glue wouldn't hold them, so we used zip ties.

| Version 1 legs | Final front leg | Tread mold |
|---|---|---|
| ![CAD render of four hooked legs](images/legs_v1_cad.png) | ![CAD render of the curved three-spoke leg](images/legs_final_cad.png) | ![CAD render of the tread mold](images/track_mold_cad.png) |

## 3. Drawing arm

A two-joint arm that holds a pencil and draws an outline from 55 points.

![Two-joint arm moving a pencil over paper](images/drawing.gif)

`go(x, y)` uses the law of cosines to turn a point into two joint angles. With link lengths `l1 = 6.6` cm and `l2 = 4.0` cm, and `d` the distance from the base to the point:

```text
elbow    = acos((l1² + l2² - d²) / (2 · l1 · l2))
shoulder = acos((l1² + d² - l2²) / (2 · l1 · d))
```

It then adds each motor's offset, since the motors' zero positions don't line up with the paper.

**Result:** the arm was precise but not accurate. It repeated the same lines every time, but the drawing didn't closely match the picture we wanted. We also wrote [SetPosition](SetPosition/SetPosition.ino), which moves a joint to any angle over serial, and it made calibration much easier.

## 4. Mapping robot

We made part of a wheel black and pointed a proximity sensor at it. Each change from dark to light counts as wheel rotation, which gives an estimate of distance. The code reads the sensor while driving a set path, without blocking either one.

| Robot | Sensor inside its cover |
|---|---|
| ![Four-wheeled robot with a black sensor cover](images/mapping_robot.jpg) | ![Black-and-white wheel facing the sensor](images/wheel_encoder.jpg) |

The cover blocks room light. Our second print failed because we made the walls 0.25 mm thick, thinner than the printer's 0.4 mm nozzle.

**Result:** we compared our estimate with a motion capture system, and the two did not match. With one sensor on one wheel, the robot can't tell a turn from driving straight, and most of our path was a turn. Averaging sensors on the left and right wheels would help.

| Path from motion capture (shape only) | Our encoder's distance estimate |
|---|---|
| ![Looping path recorded by motion capture](images/mocap_path.png) | ![Encoder distance rising in steps over time](images/encoder_distance.png) |

*The units on the motion capture axes still need checking, so use that plot for the shape of the path only.*

## 5. Soft actuators

**Bending actuator:** silicone cast in a 3D-printed mold. Air inflates the thin-walled chambers, so the finger curls.

![Silicone finger curling](images/bending_actuator.jpg)

**McKibben muscle:** a balloon inside a braided mesh. Air makes it wider and shorter, so it pulls like a muscle. At high pressure the balloon pushed through the mesh and burst, so we cut off the damaged part and sealed it again.

| Relaxed | Contracted |
|---|---|
| ![Thin relaxed braided actuator](images/muscle_relaxed.jpg) | ![Fatter, shorter inflated actuator](images/muscle_contracted.jpg) |

## Running the code

- **Board:** ROBOTIS OpenRB-150 with DYNAMIXEL servos (Protocol 2.0, 1 Mbps)
- **Libraries (Arduino Library Manager):** Dynamixel2Arduino, DynamixelShield, SparkFun VCNL4040
- **Motor IDs:** each motor needs its own ID. Connect one motor at a time, set `NEW_DXL_ID` in [SetMotorID](SetMotorID/SetMotorID.ino), and upload it.

The code is as we submitted it, so speeds, offsets and thresholds are tuned to our robots.

## Credits

Alan Zhang and Yamani Mpofu, COMP 353, Wesleyan University. The bending actuator mold and the base wheel model were provided, not our own designs.

Some sketches are adapted from ROBOTIS example code and keep its Apache 2.0 license header.
