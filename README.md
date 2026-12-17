# Pico Adjustable Distance Alert

A Raspberry Pi Pico distance alert using an HC-SR04 ultrasonic sensor. A potentiometer sets the trigger distance (5 to 100 cm) and a push button cycles the LED mode: solid, blinking, or off.

![Circuit](images/circuit.jpg)

## Components
- Raspberry Pi Pico
- HC-SR04 ultrasonic sensor
- LED and 220 Ω resistor
- 10 kΩ potentiometer
- Push button
- 2 × 2.2 kΩ resistors (voltage divider for Echo)
- Breadboard and jumper wires

## Wiring

| Component | Pico pin |
|---|---|
| HC-SR04 VCC | Pin 40 (VBUS, 5V) |
| HC-SR04 GND | GND |
| HC-SR04 Trig | GP3 |
| HC-SR04 Echo | GP2 (through voltage divider) |
| LED (+) via 220 Ω | GP15 |
| LED (−) | GND |
| Potentiometer left leg | 3V3 (pin 36) |
| Potentiometer middle leg | GP26 (pin 31) |
| Potentiometer right leg | GND |
| Push button | GP20 (pin 26) and GND |

**Voltage divider:** Echo outputs 5V, but Pico GPIO is 3.3V only. Echo goes through two resistors in series to GND, and GP2 connects to the middle point.

## Features
- Alert distance set by potentiometer (averaged ADC readings to reduce noise)
- Button with software debounce cycles SOLID, BLINK, OFF
- Non-blocking code using `millis()`, so the button stays responsive
- Serial Monitor output at 115200 baud: distance, alert limit and mode

## How it works
1. The Pico sends a 10 µs pulse on Trig.
2. The sensor raises Echo for as long as the sound takes to return.
3. The Pico measures that time with `pulseIn()`:
   `distance (cm) = time (µs) × 0.0343 / 2`
4. If the distance is below the potentiometer's setting, the LED reacts according to the selected mode.

## Setup
1. Install Arduino IDE.
2. Add this URL in Preferences, Additional Boards Manager URLs:
   `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
3. Install **Raspberry Pi Pico/RP2040** in Boards Manager.
4. Select **Raspberry Pi Pico**, open `adjustable_alert/adjustable_alert.ino`, and upload.
5. Open Serial Monitor at **115200** baud.

## Demo
![Demo](images/demo.gif)

## What I learned
- Reading analog input with the Pico ADC (3.3V max)
- Using `INPUT_PULLUP` so a button needs no external resistor
- Debouncing a button in software
- Replacing `delay()` with `millis()` timing
- Reducing a 5V signal to 3.3V with a voltage divider

## Future improvements
- Hysteresis to stop flicker at the threshold
- Buzzer output
- OLED display for distance and settings

## Related
Basic version: https://github.com/<your-username>/pico-ultrasonic-proximity-alert
