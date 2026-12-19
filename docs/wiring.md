# Wiring

Pin numbers come from the sketch `firmware/automatic_car_gate/automatic_car_gate.ino`.
Supply voltage and exact pin labels depend on the parts used - check their datasheets.

```mermaid
flowchart LR
    subgraph Arduino
        D9[D9]
        D10[D10]
        D3[D3]
        GND[GND]
    end
    subgraph Ultrasonic sensor
        TRIG[TRIG]
        ECHO[ECHO]
        SGND[GND]
    end
    D9 --> TRIG
    ECHO --> D10
    D3 --> SV[Servo signal]
    GND --- SGND
```

Power for the sensor and the servo: **(to confirm - add how the original build was powered)**.
Whatever supply is used, its ground must be connected to the Arduino ground.

A photo or a Fritzing/KiCad drawing of the real circuit can be added in
`docs/images/` and linked here.
