# MuBalance · A self-balancing cow

[Português](README.pt-BR.md) · [Firmware notes](technical.md) · [Arduino sketch](MuBalance/MuBalance.ino)

Our professors in the Mechatronic Systems and Robotics track challenged us to build a robot that could balance on two wheels. We gave ours horns, ears and the name MuBalance.

How do you keep a cow upright on two wheels? Watch the wheels when the body starts to lean. They roll under the falling mass, moving the support point to catch it. MuBalance is a miniature **inverted pendulum** built around an Arduino MKR Zero and an MPU6050.

| On the bench | On the floor |
| :---: | :---: |
| ![Hands release the robot on a workbench](assets/bench.gif) | ![MuBalance rolls across the floor while staying upright](assets/floor.gif) |

The floor test shows why balancing and parking are separate control problems. The robot can travel several wheel diameters while remaining upright. The firmware regulates **tilt**. It has no wheel position feedback or command to return to a starting point.

## Inside the cow

| Front view | Breadboard side |
| :---: | :---: |
| ![Clear cow outline, battery and two wheels](assets/front.jpg) | ![Vertical breadboard with the IMU at the top and motor drivers near the axle](assets/electronics.jpg) |

The transparent ears and horns extend past the narrow body. In the front view the eyes sit right on the battery. On the other side, a single vertical breadboard carries the sensing, computing and motor electronics.

[Enlarge the electronics close-up](assets/board.jpg)

| Location | Component | Role |
| --- | --- | --- |
| Top of breadboard | MPU6050 IMU | Sends acceleration and angular velocity over I²C at address `0x68` |
| Center | Arduino MKR Zero | Reads the IMU, computes the correction and updates four motor outputs |
| Bottom | Two motor driver modules | Apply the direction and PWM signals to the motors |
| Axle | Pololu motors, wheels and motor mounts | Move the support point forward or backward |
| Behind the eyes | Single-cell (1S) battery | Powers the robot and recharges through the Arduino’s onboard charging circuit |

The close-up shows the MKR ZERO marking. The firmware specifies the two drivers’ input pins but does not identify their model.

## Dealing with IMU noise

One challenge on the bench was telling a real fall from fluctuations in the IMU readings. Reacting to every fluctuation could make the wheels correct for motion that never happened. Too much smoothing has a cost, too. Once the cow starts tipping, any delay leaves less time to catch it.

The firmware takes two paths through the sensor data. A Kalman filter smooths the tilt error calculated from the accelerometer. The gyroscope supplies angular velocity directly to the controller. This lets the robot respond to rotation without estimating the rate from the difference between two noisy angle readings.

## How the controller catches a lean

1. **Estimate tilt.** [The sensor code](MuBalance/capteur.cpp) calculates tilt from all three accelerometer axes. The sketch subtracts the target of **−8.775°** and smooths the error with a scalar Kalman filter.
2. **Respond to motion.** [The controller](MuBalance/MuBalance.ino) combines the signed square of the error, a limited integral and the gyroscope’s Z rate. The gyro enters the control law directly, outside the filter.
3. **Drive both wheels.** The same correction goes to both motors. [The motor routine](MuBalance/moteur.cpp) adapts it to each wheel and direction. At an absolute filtered error of **55° or more**, the controller requests zero.

The signed square makes this a nonlinear PID-style controller. At 2° the proportional contribution is 1.6 command units. At 4° it rises to 6.4. Doubling the tilt error quadruples this part of the correction.

## Why the wheels get different PWM values

A small command can leave a motor stationary. MuBalance uses four starting offsets so that each motor can respond differently in each direction. Left and right are defined **facing the breadboard**.

| Wheel | Positive pin / offset | Negative pin / offset | PWM at +20 | PWM at −20 |
| --- | --- | --- | ---: | ---: |
| M1 · right | D4 / 55 | D5 / 37 | 70 | 54 |
| M2 · left | D7 / 45 | D6 / 30 | 61 | 47 |

![Signed PWM for each motor near zero](assets/pwm-en.png)

The plot shows the difference between the two pin values for each motor. At zero the firmware writes 1 to both pins. The [desktop test](tests/check.cpp) checks 601 integer commands from −300 to +300 against the original motor routine. This verifies the software mapping. Measuring wheel speed or settling time would require separate instrumentation.

## Run and tune

Open [MuBalance.ino](MuBalance/MuBalance.ino) with its adjacent source files in Arduino IDE. Select Arduino MKR Zero, install the Arduino SAMD board package and SimpleKalmanFilter, and use the core’s Wire library. Check the motor polarity and IMU orientation with the wheels clear of the surface before a free-standing test.

Use the serial monitor at **115200 baud** with a newline. Send one command per line, for example `kp0.4`, `ki2.5`, `kd3` or `tgt=-8.775`. Changes last until reset.

**Tuning detail.** The integral uses microseconds. An error of just 1° over 1 ms already drives an empty accumulator to its limit. See the [equations, timing and reproducible test](technical.md) before changing the gains.
