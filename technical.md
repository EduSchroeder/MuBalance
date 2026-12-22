# MuBalance · Firmware notes

[Project overview](README.md) · [Visão geral](README.pt-BR.md)

## Measuring tilt

[capteur.cpp](MuBalance/capteur.cpp) wakes the MPU6050 by writing zero to register `0x6B` at I²C address `0x68`. Each sample reads 14 bytes from `0x3B`. The code skips temperature in the control law and scales acceleration by 16,384 counts/g and angular velocity by 131 counts/(°/s).

The balance loop uses the variable `angles.z`. Its name refers to the project’s convention. The calculation uses gravity to estimate tilt, so it cannot measure absolute heading.

$$
\\theta_k = \\frac{180}{\\pi}\\operatorname{atan2}(-a_x,\\sqrt{a_y^2+a_z^2})
$$

[MuBalance.ino](MuBalance/MuBalance.ino) subtracts the target before calling `SimpleKalmanFilter(1, 1, 0.015)`. The scalar filter receives only the accelerometer-derived error. The gyroscope feeds the controller separately.

## One control update

| Stage | Expression in the sketch | Interpretation |
| --- | --- | --- |
| Error | `e = filter(angles.z - target)` | Filtered tilt relative to the setpoint |
| Proportional | `P = e * abs(e)` | Signed square |
| Integral | `I = clamp(I + e * dt, -100, 100)` | Limited accumulator |
| Rate | `D = readings.gz` | Measured angular rate in °/s |
| Command | `u = 0.4*P + 2.5*I + 3*D` | Same request for both motors |

The timer waits for at least 1,000 µs between updates. Sensor reads, computation and serial output can extend this interval. A sustained 1 kHz loop would require timing measurements.

**A detail that matters for tuning.** The sketch multiplies by elapsed microseconds directly. For a constant 1° filtered error and a 1,000 µs update, an initially empty accumulator reaches its +100 limit in one step. The integral contribution alone then equals +250 on a ±255 scale. Converting time to seconds would require retuning the integral gain. The accumulator continues updating outside the tilt window.

## From command to pins

[moteur.cpp](MuBalance/moteur.cpp) receives an integer, so fractional commands truncate toward zero. It limits the value to ±255. For a nonzero command and the corresponding offset $z$, the active pin receives

$$
p=z+\\left\\lfloor\\frac{(255-z)|u|}{255}\\right\\rfloor
$$

The opposite pin receives zero. For example, a command of +20 gives 70 on pin 4 and 61 on pin 7. A command of −20 gives 54 on pin 5 and 47 on pin 6.

If the absolute filtered error reaches 55° the sketch requests zero from both channels. The same branch runs for an integer command of zero. It writes `analogWrite(pin, 1)` to both inputs of each motor. The electrical effect depends on the board and driver. Verify PWM capability on pins 4, 5, 6 and 7 before porting.

## Serial tuning

Open the sketch folder in the Arduino IDE with the appropriate board core, Wire and SimpleKalmanFilter. The sketch uses the board’s default I²C pins. Open the serial monitor at 115200 baud and terminate each line with CR or LF.

| Example | Effect |
| --- | --- |
| `kp0.4` | Set the signed-square coefficient |
| `ki2.5` | Set the accumulator coefficient |
| `kd3` | Set the angular rate coefficient |
| `tgt=-8.775` | Set the target in degrees |

The target parser only checks the initial `t` and starts reading the number at character five. Keep the four-character prefix `tgt=`. Values are held in RAM and revert to the sketch defaults after restart.

## Reproducing the PWM plot

From the repository root with a C++ compiler, Python, NumPy and Matplotlib installed, run the following commands.

```sh
g++ -Itests -IMuBalance tests/check.cpp -o check
./check > pwm.txt
python3 graph.py
```

The test substitutes a recording stub for Arduino pin writes and exercises the original motor function for each integer from −300 to +300. It checks both channels including direction, saturation and zero. The chart zooms in near zero. This test does not measure physical speed, torque or stability.
