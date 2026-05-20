# Roach

A small robot that **moves away from bright light**. A light sensor on the microcontroller reads ambient brightness; when it crosses a threshold, the drive motors run briefly, alternating direction on each event so the robot does not always escape the same way.

## How it works

1. **Sense** — `analogRead(36)` returns a value from roughly 0 (dark) to 4095 (bright) on a typical ESP32 ADC.
2. **Compare** — If the reading is above `2800`, the firmware treats the area as “too bright.”
3. **React** — Motors turn on for one second using one of two pin patterns (`direction` toggles after each bright event).
4. **Rest** — Below the threshold, all motor outputs are driven LOW so the robot stops.

Open the **Serial Monitor** at **9600 baud** to see live sensor values. Use those numbers to adjust `2800` if the robot reacts too early or too late for your lighting and sensor.

## Hardware

This sketch targets a board with **ESP32-style pins** (e.g. ESP32 Dev Module):

| Function        | GPIO | Notes                          |
|-----------------|------|--------------------------------|
| Motor A         | 16, 17 | One H-bridge or driver channel |
| Motor B         | 27, 18 | Second channel                 |
| Light sensor    | 36   | Analog input (ADC1)            |

Wiring depends on your motor driver (L298N, DRV8833, etc.). Each pair of pins should match how your driver expects “forward” and “reverse” for that side. Swap HIGH/LOW on a pair if a wheel runs backward.

Power, ground, and motor driver enable pins must be connected per your driver’s datasheet; this sketch only toggles the four direction/control outputs listed above.

## Software requirements

- [Arduino IDE](https://www.arduino.cc/en/software) 2.x or 1.8.x, **or** Arduino IDE 2 with the ESP32 core installed
- **ESP32 board support**: Board Manager → search **“esp32”** → install **esp32** by Espressif Systems

## How to run

1. Clone or copy this folder so it contains `Roach.ino` (Arduino expects the folder name to match the sketch name).
2. Connect the board by USB.
3. In the IDE:
   - **Tools → Board** → your ESP32 board (e.g. *ESP32 Dev Module*).
   - **Tools → Port** → the COM port for your board (Windows) or `/dev/cu...` (macOS).
4. Click **Upload** (→).
5. After upload, open **Tools → Serial Monitor**, set baud to **9600**, and watch `lux` values while shining a light on the sensor.
6. Tune the threshold in code if needed:

   ```cpp
   if (lux > 2800) {
   ```

   Lower the number to trigger in dimmer light; raise it to require brighter light before moving.

## Calibration tips

- Read serial values in **your** room: ceiling lights, windows, and different LDRs change the useful threshold.
- If the robot never moves, lower `2800` or check that the sensor is on pin **36** and wired correctly.
- If it runs constantly, raise `2800` or shade the sensor.
- `delay(1000)` controls how long each escape burst lasts; shorten for quicker twitches, lengthen for longer rolls.

## Project layout

```
Roach/
├── Roach.ino    # Main firmware
└── README.md    # This file
```

## License

Add a license here if you plan to share the project publicly.
