# Automatic Car Gate (Arduino)

A small Arduino project that opens a gate when a vehicle (or any object) comes close. An ultrasonic sensor measures distance; when something is closer than 20 cm, a servo swings the gate open, holds it for 3 seconds and closes it again.

> **Status:** firmware is available in this repository. Photos, a demo video and recorded test results have not been added yet (see [Demo](#demo)). This README only describes what the code does, not measured performance.

## Overview

The sketch runs a simple loop:

1. Send a 10 µs pulse on the sensor's trigger pin.
2. Measure how long the echo pin stays HIGH.
3. Convert that time to a distance in centimetres.
4. If the distance is greater than 0 and less than 20 cm, open the gate (servo to 90°), wait 3 s, then close it (servo to 0°).
5. Wait 500 ms and repeat.

## Features

- Contactless detection with an ultrasonic distance sensor
- Servo-driven gate (0° = closed, 90° = open)
- Fixed 3-second open time
- Distance readings printed to the Serial Monitor (9600 baud)

## Hardware

Items marked **(to confirm)** are not recorded in the project files, so they are left open on purpose.

| Component | Notes |
|---|---|
| Arduino-compatible board | **(to confirm)** model. The sketch uses digital pins 3, 9 and 10 and the `Servo` library |
| Ultrasonic distance sensor | Trigger/echo type (the code uses a trigger pin and an echo pin, as on an HC-SR04-style module). Exact module **(to confirm)** |
| Servo motor | Drives the gate. Model **(to confirm)** |
| Gate arm / mechanical parts | **(to confirm)** and add photos |
| Power supply | **(to confirm)** |
| Jumper wires, breadboard | |

## Pin configuration

| Arduino pin | Connected to | Direction |
|---|---|---|
| D9 | Ultrasonic sensor `TRIG` | Output |
| D10 | Ultrasonic sensor `ECHO` | Input |
| D3 | Servo signal (`gateServo`) | Output |

Power and ground for the sensor and servo are not defined in the code. Grounds must be common. See [`docs/wiring.md`](docs/wiring.md).

## Working principle

**Distance measurement.** `pulseIn(echoPin, HIGH)` returns the echo time in microseconds. The distance is calculated as `duration * 0.034 / 2` (sound travels about 0.034 cm per microsecond; the result is halved because the pulse goes to the object and back). The result is stored in an `int`, so it is whole centimetres.

**Gate control.** Distance values between 1 and 19 cm open the gate. A distance of 0 is treated as "no echo received" and ignored.

| Parameter | Value in code |
|---|---|
| Detection threshold | `distance > 0 && distance < 20` (cm) |
| Gate closed angle | 0° |
| Gate open angle | 90° |
| Open time | 3000 ms |
| Delay between measurements | 500 ms |

## Software requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (or `arduino-cli`)
- `Servo` library (included with the Arduino IDE; no extra install)

## Setup and run

1. Wire the circuit as in the pin table above.
2. Open `firmware/automatic_car_gate/automatic_car_gate.ino` in the Arduino IDE.
3. Select your board and port under **Tools**.
4. Upload the sketch.
5. Open **Serial Monitor** at **9600 baud** to watch the `Distance:` readings.
6. Place an object 1-19 cm in front of the sensor; the gate should open for 3 s.

> The sketch has not been compiled or run as part of preparing this repository; the original project was only reorganised and commented.

## Repository structure

```
automatic-car-gate-arduino/
├── firmware/
│   └── automatic_car_gate/
│       └── automatic_car_gate.ino   # main sketch
├── docs/
│   ├── wiring.md                    # connection diagram
│   └── images/                      # photos (to be added)
├── .gitignore
├── LICENSE
└── README.md
```

## Notes on the code

Points noticed while documenting the sketch. The code is unchanged; these are open items, not test results.

- The gate is **closed after exactly 3 seconds without checking whether the object is still in front of the sensor**, so an object that stays close could be in the way of the closing gate.
- `pulseIn()` is called without a timeout argument, so with no echo the loop can wait up to its default of 1 second per measurement.
- The 20 cm threshold and 3 s open time are fixed in the code.

## Demo

- Photo of the gate: _to be added_ (`docs/images/`)
- Wiring photo: _to be added_
- Demo video: _to be added_

## License

Released under the [MIT License](LICENSE).

## Author

Maintained by [@tejasmore10](https://github.com/tejasmore10).
