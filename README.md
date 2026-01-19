# Line Following Robot (Arduino)

This project implements a simple two-sensor line following robot using an Arduino, two DC motors, a motor driver (L298N or L293D), and two digital IR line tracking sensors. The robot follows a black line on a light background and adjusts its movement to stay on track.

---

## Features

- Two digital reflectance sensors (left and right)
- Differential drive using two DC motors
- Simple logical control (forward, left, right, stop)
- PWM-based speed control
- No external libraries required
- Suitable for educational demonstrations

---

## How It Works

Each sensor outputs:

- `LOW` when detecting the black line
- `HIGH` on the white surface

Control logic:

| Left Sensor | Right Sensor | Action     |
|-------------|--------------|------------|
| LOW         | LOW          | Forward    |
| HIGH        | LOW          | Turn Left  |
| LOW         | HIGH         | Turn Right |
| HIGH        | HIGH         | Stop       |

---

## Hardware Requirements

- Arduino Uno (or compatible board)
- L298N / L293D motor driver
- 2× DC geared motors with wheels
- 2× Digital IR line sensors
- Chassis
- Battery pack
- Connecting wires

---

## Pin Configuration

| Component      | Arduino Pin |
|----------------|-------------|
| Right Motor D1 | 8           |
| Right Motor D2 | 9           |
| Left Motor D1  | 10          |
| Left Motor D2  | 11          |
| Right Enable   | 3 (PWM)     |
| Left Enable    | 5 (PWM)     |
| Right Sensor   | 6           |
| Left Sensor    | 7           |
| LED            | 13          |

---

## Speed Parameters

These values can be tuned as needed:

```cpp
vspeed = 100;   // Forward speed
tspeed = 255;   // Turning speed
tdelay = 20;    // Turn correction delay (ms)
