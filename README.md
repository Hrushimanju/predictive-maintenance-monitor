# Motor Vibration Monitor

**Self-funded hardware project | Liverpool, UK | 2026**

A low-cost proof of concept that learns a motor's normal vibration and shows a warning when it changes.

## The problem

Unexpected machine failures are expensive, and full monitoring systems are often out of reach for small workshops. I wanted to see how much a few cheap parts could do.

## What it does

- Runs a small DC motor and reads an MPU6050 accelerometer.
- Takes 100 readings at start-up and averages them to learn what normal looks like.
- Compares every new reading with that baseline.
- Shows `NORMAL` or `ANOMALY!` and the size of the change on a 16x2 LCD. The alarm limit is 0.50.
- Sends the change and the limit over USB, so the Arduino Serial Plotter can graph them.

## What it does not do

- It does not say which fault caused the change. It cannot tell bearing wear from imbalance or looseness.
- It reads about 20 times a second, which is too slow to analyse vibration frequencies.
- It does not save data to a file.

## Test results

| Test | Change from baseline | Display |
|---|---|---|
| Motor running normally | 0.00 to 0.02 | NORMAL |
| Resistance pressed against the shaft | up to 2.53 | ANOMALY! |

The highest reading is at about the limit of what the sensor can report on its default range, and electrical noise from the motor also garbled some of the logs. Read it as "a large change", not as a precise measurement.

## Problems I fixed

| Symptom | Cause | Fix |
|---|---|---|
| Start-up froze while scanning for devices | LCD was not getting enough power | Powered the LCD straight from the Arduino 5V pin |
| Accelerometer not found | Loose, unsoldered header pins | Wedged the pins for firm contact |
| Board restarted during tests | Stalled motor pulled the supply voltage down | Stopped stalling the shaft fully |
| Motor did not turn | Motor was on the wrong driver channel | Moved it to OA1 and OA2 |

## Hardware

| Part | Purpose | Cost |
|---|---|---|
| Arduino Nano | Controller | already owned |
| MPU6050 (GY-521) | Vibration sensing | £3 |
| TT gear motor, 200 RPM | Motor under test | £2 |
| L9110S motor driver | Motor control | £1 |
| 1602 LCD with I2C | Status display | £8 |
| Breadboard and wires | Prototyping | £9 |

These parts come to £23. I spent about £50 on the project in total.

## Files

- `vibration_monitor.ino`: the Arduino code
- `WIRING_GUIDE.txt`: pin connections
- `CH340_DRIVER_FIX.md`: Windows 11 fix for the Nano's USB driver

## Status

Working breadboard prototype. The sensor's header pins are not soldered, so the connection can work loose.

Next steps:

1. Solder the sensor pins.
2. Add 100 nF capacitors across the motor terminals to cut electrical noise.
3. Repeat the tests and log the results.

## Who did what

I bought the parts, did the wiring, ran the tests and fixed the faults. The code was written with AI tools.
