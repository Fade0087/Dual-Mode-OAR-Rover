# Wiring Reference — Current Firmware Pin Map

This page lists the Arduino signal pins used by the current firmware file:

`firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino`

The pin assignments below are taken from that sketch. They replace older pin tables that refer to the L298N driver or different HC-05 pins.

> **Note:** This is a firmware signal map, not a complete as-built power schematic. Verify the battery pack, TB6612FNG supply pins (`VM`/`VCC`), LM2596 output (`5 V`), `STBY` wiring, and common ground before applying power.

## 1. Motor driver signal pins

The current firmware is written for a **TB6612FNG** motor driver.

| Arduino UNO pin | TB6612FNG signal | Purpose |
|---|---|---|
| D5 | PWMA | Left motor speed control |
| D2 | AIN1 | Left motor direction input 1 |
| D4 | AIN2 | Left motor direction input 2 |
| D6 | PWMB | Right motor speed control |
| D7 | BIN1 | Right motor direction input 1 |
| D8 | BIN2 | Right motor direction input 2 |
| 5 V logic rail | STBY | Firmware comment says to hold the driver out of standby by connecting STBY to 5 V |

Verify that the motor outputs connect to the left and right motor groups according to the actual chassis wiring, and confirm forward, reverse, pivot-left, and pivot-right directions with the wheels lifted clear before running on the floor.

## 2. Sensors and servos

| Part | Signal | Arduino UNO pin |
|---|---|---|
| Left HC-SR04 | TRIG | A0 |
| Left HC-SR04 | ECHO | A1 |
| Right HC-SR04 | TRIG | A2 |
| Right HC-SR04 | ECHO | A3 |
| Left servo | Signal | D9 |
| Right servo | Signal | D10 |

The firmware moves the left sensor through `0°–90°` and the right sensor through `90°–180°`, in `15°` steps. It waits `55 ms` after a servo movement before the next sensor reading and keeps a `40 ms` gap between the left and right ultrasonic measurements.

## 3. HC-05 Bluetooth serial pins

The sketch defines `rx = D11` and `tx = D3`, then creates `SoftwareSerial btSerial(rx, tx)`.

| Arduino UNO pin | Connects to HC-05 pin | Direction from Arduino's point of view |
|---|---|---|
| D11 (SoftwareSerial RX) | HC-05 TXD | Arduino receives data from the module |
| D3 (SoftwareSerial TX) | HC-05 RXD | Arduino sends data to the module |

The HC-05 TXD/RXD lines are crossed in this way because one device's transmit line must reach the other device's receive line.

> **Voltage note:** HC-05 breakout boards vary. Confirm your module's RXD input-level requirements (and add a voltage divider/level shifter if needed for `5 V` Arduino TX → `3.3 V` RXD).

The firmware uses **9600 baud**.

## 4. Buttons and LEDs

| Function | Arduino UNO pin | Notes |
|---|---|---|
| Save Q-table button | D12 | Configured as `INPUT_PULLUP`; the button input is active LOW. |
| Wipe Q-table button | D1 | Configured as `INPUT_PULLUP`; the button input is active LOW. |
| Yellow LED | D13 | Proximity / status indicator |
| Green LED | A4 | Clear-state / save indicator |
| Red LED | A5 | Critical-state / wipe indicator |

Each LED must have an appropriate current-limiting resistor in series. The old BOM lists three 220 Ω resistors.

### D1 warning (shared with hardware UART TX)

`D1` is the Arduino UNO hardware UART TX pin as well as the firmware's Wipe-button pin. Avoid pressing the Wipe button during USB sketch uploads or serial activity.

## 5. Power architecture

The build follows this general power arrangement:

- A battery pack supplies the rover motor rail (`VM`).
- An LM2596 buck converter provides a regulated **5 V logic rail** (`VCC`, sensors, servos, and HC-05).
- The motor supply is kept separate from the regulated logic rail.
- All low-voltage sections share a **common ground**.

> **Before powering:** a single labelled as-built power schematic is still to be added. Confirm battery chemistry/voltage, LM2596 output (`5 V` measured with a multimeter), TB6612FNG `VM`/`VCC`/`STBY` pins, HC-05 logic level, and motor polarity before connecting the battery. Disconnect power before changing wiring.

## 6. Known legacy documentation conflicts

Do not follow these old details without checking the current sketch:

- The old wiring guide uses an **L298N** and its ENA/ENB connections. The current firmware uses a **TB6612FNG**.
- The old pin table lists HC-05 pins D5/D6; the current sketch uses D11 for SoftwareSerial RX and D3 for SoftwareSerial TX.
- The old wiring guide reverses the HC-05 signal labels in its connection list. Use the direction table in section 3 above.
- The old BOM says the Wipe button is on D3. The current sketch assigns it to D1.

The Arduino sketch is the source for the current firmware pin definitions, but the final physical wiring must still be checked against the assembled rover. A signal pin listed here is not proof that the matching physical wire has been connected or tested.
