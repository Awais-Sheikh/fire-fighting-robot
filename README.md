# Multi-Sensor Fusion Based Autonomous Fire Detection and Suppression Robot

BS Information Technology thesis (2026), Government Graduate College Muzaffargarh, affiliated with Ghazi University, Dera Ghazi Khan.

Supervisor: Muhammad Nadeem

## Problem
Detect a fire early and suppress it with a small autonomous robot.

## How it works
```mermaid
flowchart TD
    A[Read flame, smoke and distance sensors] --> B{Flame ahead?}
    B -- Yes, within 20 cm --> C[Stop and run pump]
    B -- Yes, farther --> D[Drive forward]
    B -- No --> E{Flame left or right?}
    E -- Yes --> F[Turn towards flame]
    E -- No --> G{Smoke?}
    G -- Yes --> H[Turn and search]
    G -- No --> I[Stop]
    C --> A
    D --> A
    F --> A
    H --> A
    I --> A
```

## Hardware
- Arduino Uno
- 3 flame sensors (left, centre, right)
- MQ-2 smoke sensor
- HC-SR04 ultrasonic sensor
- L298N motor driver, robot chassis with DC motors
- 5 V relay and water pump, buzzer

## Software
Embedded C, Arduino IDE

## Project status
The original files were lost in a hard drive failure. This is a rebuilt version. The decision logic was checked in a software simulation; **it has not yet been tested on hardware.**

## Wiring
| Part | Arduino pin |
|---|---|
| Flame sensors L, C, R (DO) | 2, 3, 4 |
| MQ-2 (AO) | A0 |
| HC-SR04 TRIG, ECHO | 12, 13 |
| L298N ENA, IN1, IN2 | 5, 7, 8 |
| L298N ENB, IN3, IN4 | 6, 9, 10 |
| Relay IN | 11 |
| Buzzer | A1 |

Use a separate battery for the motors and pump, and connect all grounds together.

## Getting started
1. Open `fire_robot/fire_robot.ino` in the Arduino IDE.
2. Select **Arduino Uno** and upload.
3. Open the Serial Monitor at 9600 baud and set `SMOKE_LIMIT`.

## Limitations
- Flame sensors can be triggered by sunlight and other infrared sources.
- Suitable only for small, supervised test flames.
