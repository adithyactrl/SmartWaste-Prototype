# Arduino Smart Dustbin

An Arduino Uno-based automatic dustbin lid prototype using an HC-SR04 ultrasonic sensor and a servo motor. When an object is detected within the configured distance, the servo moves the lid to its open position. When the object is no longer within the threshold, the servo returns to the closed position.

## Features

- Automatic proximity detection using an HC-SR04
- Servo-controlled lid
- Green LED while the object is within the trigger range
- Red LED when the system is in its idle/closed state
- Simple threshold-based embedded control

## Components

- Arduino Uno
- HC-SR04 ultrasonic sensor
- SG90 or compatible servo motor
- Red and green LEDs with current-limiting resistors
- Breadboard and jumper wires

## Pin connections

### HC-SR04

| Sensor pin | Arduino pin |
|---|---:|
| VCC | 5V |
| GND | GND |
| TRIG | D7 |
| ECHO | D6 |

### Servo

| Servo wire | Arduino pin |
|---|---:|
| VCC | 5V |
| GND | GND |
| Signal | D9 |

### Status LEDs

| LED | Arduino pin |
|---|---:|
| Red | D1 |
| Green | D2 |

Note: D1 is the Arduino Uno hardware UART TX pin. Using it for an LED can interfere with serial output or serial-upload workflows. If serial communication is needed, move the red LED to an unused GPIO and update both the wiring and sketch.

## Firmware operation

The sketch is smartbin.ino.

1. The sensor is triggered and the echo pulse duration is measured.
2. The distance is calculated in centimetres.
3. If the measured distance is below 20 cm, the green LED turns on and the servo moves to 90°.
4. Otherwise, the red LED turns on and the servo moves to 0°.
5. The loop repeats after a short delay.

## Important behaviour clarification

The current sketch does **not** implement a fixed multi-second lid-open timer. The lid remains at the open position while the measured distance stays below 20 cm; it closes when the condition becomes false. The 100 ms delay is a loop delay, not a 10-second hold-open timer.

## Current limitations / next improvements

- [ ] Add a pulseIn timeout so a missing echo cannot stall the loop for an extended period.
- [ ] Add hysteresis or filtering near the 20 cm threshold to reduce servo chatter.
- [ ] If desired, implement a non-blocking hold-open timer after the object leaves the detection zone.
- [ ] Verify the servo's actual closed and open angles mechanically.
- [ ] Record physical test evidence and sensor-distance checks.

The repository contains the Arduino sketch and a circuit image. No measured reliability or timed hold-open performance is claimed.
