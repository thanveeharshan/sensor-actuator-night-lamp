# Sensor and Actuator: Light-Activated Night Lamp

A small Arduino project that reads one sensor (a light-dependent resistor module) and drives one output (an LED) in response. When the room gets dark, the LED switches on; when it gets bright again, it switches off.

## Files

| File | Purpose |
|---|---|
| `night_lamp.ino` | Arduino code |
| `wiring_diagram.png` | Wiring diagram |
| `diagram.json` | Wokwi simulator circuit (optional, for running online) |

## Components

- Arduino Uno
- LDR (photoresistor) module with analog output (AO)
- 1 x LED
- 1 x 220 Ω resistor

## Wiring

| Part | Pin | Connects to |
|---|---|---|
| LDR module | VCC | Arduino 5V |
| LDR module | GND | Arduino GND |
| LDR module | AO | Arduino A0 |
| LED anode (+) | via 220 Ω resistor | Arduino D8 |
| LED cathode (–) | | Arduino GND |

See `wiring_diagram.png`.

## How to run

**On the Wokwi simulator**
1. Go to [wokwi.com](https://wokwi.com) and start a new Arduino Uno project.
2. Replace the code with `night_lamp.ino` and the circuit with `diagram.json` (or wire it as in the table above).
3. Press Start, then click the LDR module and change the light level.
4. Open the Serial Monitor to see the readings.

**On real hardware**
1. Wire the circuit as above.
2. Open `night_lamp.ino` in the Arduino IDE, select the board and port, and upload.
3. Open the Serial Monitor at **9600 baud**.

## How it works

- The sensor is read every **500 ms** using `millis()` rather than `delay()`, so the loop is never blocked.
- `analogRead` returns 0-1023. The LED turns on below 400 and off above 500.
- Using two thresholds (hysteresis) stops the LED flickering when the light level sits near a single cutoff.
- The current reading and LED state are printed to the Serial Monitor.

## Decisions

- **Interval:** 500 ms is fast enough to feel instant but slow enough to avoid noisy output.
- **Thresholds:** 400/500 are starting values. Adjust them after checking the readings in your lighting. Some modules read higher in the dark, in which case flip the comparisons.
- **Resistor:** 220 Ω keeps the LED current at a safe level for the Arduino pin.
