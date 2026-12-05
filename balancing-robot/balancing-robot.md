---
title: Reaction-Wheel Balancing Robot
---
A 3D-printed robot that balances using an IMU and reaction wheel control loop

<img src="Photos/photo2.jpeg" width="60%">

<img src="Photos/photo3.jpeg" width="30%"><img src="Photos/photo1.jpeg" width="30%">

### Purpose of this project
This project, while interesting on its own, is mainly a stepping stone to more advanced projects
that I want to take on in the future. Specifically, it gave me a chance to practice using sensors and PD
loops to control the output of a brushless motor, which was somewhat new to me. I ultimately want to
attempt more in-depth projects involving barometers, multiple servos & motors, and even hall-effect sensors in
the future, so this project served as a way to practice the basics of these concepts. 

### Design Overview
The robot has a 3D-printed chassis with a 60º-120º rhombus cross-section, and tries to balance on its obtuse corner when running.
A brushless motor is mounted to the face of the rhombus, and spins a 3D printed reaction wheel. By accelerating or decelerating
the reaction wheel, a torque is applied to the robot, rotating it in the opposite direction. 200 times a second, an IMU mounted near
the bottom corner of the robot measures its acceleration across the 3 spatial dimensions and its angular acceleration. This information
is what is used to control the throttle of the motor to precisely balance the robot. 

| Components | Details                                                                      |
|------------|------------------------------------------------------------------------------|
| Body       | 60º-120º rhombus, printed in ABS-GF for stiffness and dimensional accuracy   |
| Motor      | 1400kv A2212                                                                 |
| ESC        | 40A AM32 ESC with active braking                                             |
| Flywheel   | 3D printed, 53 grams, 75mm diameter                                          |
| IMU        | MPU6050                                                                      |
| Controller | Arduino UNO                                                                  |
| Battery    | 3S Lipo, 1350mah                                                             |

### Control

The robot is controlled by a standard PD-algorithm but with a few key nuances. 

The first relates to *how* the robot knows its angle
relative to vertical. One way this can be discerned is by looking at the components of gravity across the 3 axis of the accelerometer (xyz) 
to find the direction of "down", or where gravity is pointing. However, this only works when the robot itself is not accelerating, and the
only acceleration acting on it is that of gravity. So this alone obviously won't work for a dynamically balancing robot. The accelerations of
the robot can be reduced by mounting the IMU close to the axis of rotation, near the bottom corner, which *is* one of the things I did. More 
importantly, the robot incorporates gyroscope readings into its calculation to find its angle. Specifically, it integrates its angular velocity
over time to calculate its angle over small time steps, and blends this value with the accelerometer data over longer time steps, over which the
inaccuracies due to accelerations are averaged out. 

Once the robots angle is calculated, it throttles the motor proportional to its offset from vertical and its instantaneous angular velocity, 
which makes up the PD algorithm. Once tuned, this is able to balance the robot, but only for a few seconds at a time. This is because the
weight distribution of the robot is never perfectly centered; if the robot were somehow held perfectly vertical by the PD algorithm, it would 
still most likely be off of its 'true' balance angle. This forces the wheel to gradually accelerate or decelerate to compensate, up until the
wheel reaches its maximum or minimum velocity (known as saturating) and the robot falls over. TO mitigate this, the robot overages the deviation
between the wheel's neutral throttle and its actual throttle, to see if its consistently spinning faster or slower than desired. The robot then
correspondingly adjusts its target angle towards the robot's 'true' balance angle, letting the wheel stay at a neutral throttle. 

For more details, the full Arduino source code is attached in the project folder. 

### Problems Encountered

- IMU Data Cutting Off
    - When I was first testing my MPU6050 by simply printing its output to the Arduino console, the data would randomly freeze throughout my tests. To troubleshoot, I tried re-soldering many connections, forcing the sensor to restart upon freezing, lowing the sample rate, and many other things to no avail. The issue turned out to be a broken I2C pin on my Arduino UNO, and a new board solved this issue.  
- Choosing the right ESC
    - For this project, the ESC controlling the motor would not only need to speed up the motor, but also actively decelerate it, allow the robot to balance in both directions. My initial ESCs didn't have this capability, so I had to get use an ESC running AM32 software.
- Motor Vibrations
    - My initial chassis design had the motor and flywheel mounted on the front face of the robot on a 4mm thin wall. However, the whole motor and mounting section would vibrate as the motor spun. This was solved by adding stiffening ribs to the mount section and replacing the bottom corner of the robot with a TPU strip to dampen vibrations against the ground.

## Results

- Successfully balanced for several 48s test runs (stopped by a programmed safety timeout)
- Recovered from light taps to the robot chassis

<video src="test_run.mp4" controls muted width="300"></video>

*Roughly 40s test run, programmed to stop at the end throuhgout a safety timeout.*

## Files

- [Arduino source code](https://github.com/Backpropagator0/backpropagator0.github.io/blob/main/balancing-robot/source-code.ino)
- CAD Files:
  [chassis](https://github.com/Backpropagator0/backpropagator0.github.io/blob/main/balancing-robot/cad/RobotChasis.stl) ·
  [reaction wheel](https://github.com/Backpropagator0/backpropagator0.github.io/blob/main/balancing-robot/cad/ReactionWheel.stl) ·
  [TPU insert](https://github.com/Backpropagator0/backpropagator0.github.io/blob/main/balancing-robot/cad/TPUInsert.stl)

