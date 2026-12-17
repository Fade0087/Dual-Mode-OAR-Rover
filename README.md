# Convertible AI-Powered OAR & RC Rover

![Status](https://img.shields.io/badge/Status-v1.0%20Autonomous%20Active-yellow)
![Next Phase](https://img.shields.io/badge/Roadmap-RC%20Mode%20Switch-blue)
![MCU](https://img.shields.io/badge/MCU-Arduino%20UNO-00979D)
![Algorithm](https://img.shields.io/badge/RL-Tabular%20Q--Learning%20(16x4)-blueviolet)
![Telemetry](https://img.shields.io/badge/Console-Web%20Serial%20API-06b6d4)

A mobile rover that learns to navigate around obstacles on its own using tabular Q-learning on an Arduino UNO, paired with a browser-based telemetry console and a planned manual RC mode switch.

![AI-Powered OAR Prototype Before Wiring](docs/images/PreConnections1.jpeg)
![AI-Powered OAR Prototype Wired](docs/images/PostConnection1.jpeg)

## What This Project Does

Most low-cost obstacle-avoidance cars rely on fixed `if-else` distance thresholds. This rover runs a **16-state by 4-action Q-learning agent** directly on an Arduino UNO.

At first boot, the rover explores four discrete actions (forward, pivot right, pivot left, reverse) and updates its Q-table from distance-band rewards. Pressing the Save button (`D12`) writes the `16 x 4` Q-table (`260 bytes` including a 4-byte magic header) to EEPROM so the rover boots straight into exploitation mode (`epsilon = 0`).

### Current Hardware & Firmware Highlights
- **Complementary Sweeping Sonar:** Two servo-mounted HC-SR04 sensors sweep `0-90 deg` (left) and `90-180 deg` (right) simultaneously in `15 deg` steps with a `55 ms` settle window before pinging, keeping the forward cone covered at all times.
- **Non-Blocking Loop:** Sensor pinging, `40 ms` cross-talk gaps, servo stepping, button debouncing, LED updates, and `350 ms` Q-learning ticks run on `millis()` and `micros()` timers without `delay()` calls in `loop()`.
- **Chassis-Calibrated Bands:** Distance thresholds (`> 115 cm` Far, `76-115 cm` Medium, `41-75 cm` Close, `<= 40 cm` Critical) are derived from the `27 x 16 cm` chassis footprint, `15.69 cm` swept spin radius, and `3.5 cm` sensor recess.
- **TB6612FNG MOSFET Motor Stage:** Uses active short-brake on stop (`IN1 = IN2 = HIGH`) and calibrated PWM (`125` cruise, `150` pivot) to overcome 4WD skid-steer scrub without the ~2.5 V drop of an L298N.
- **Live Browser Console:** Opening `dashboard/index.html` in Chrome or Edge connects over USB or HC-05 Bluetooth SPP via the Web Serial API, displaying a 3D digital twin, 16-state Q-matrix, oscilloscope, and a 2D raycast arena simulator.

## Documentation
- [`docs/carDimensions.md`](docs/carDimensions.md): Measured chassis, wheelbase, spin radius, and sensor mast geometry
- [`docs/wiring.md`](docs/wiring.md): Arduino UNO pinout, power distribution, and pre-power checks
- [`docs/bom.md`](docs/bom.md): Itemized Bill of Materials and cost breakdown
- [`docs/architecture.md`](docs/architecture.md): 16-state encoding, Bellman updates, reward shaping, and telemetry format
- [`BUILD_LOG.md`](BUILD_LOG.md): Chronological engineering log of assembly, calibration, and bug fixes

## Running the Project

### 1. Clone the Repo
```bash
git clone https://github.com/Fade0087/Dual-Mode-OAR-Rover.git
cd Dual-Mode-OAR-Rover
```

### 2. Upload the Arduino Sketch
1. Open `firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino` in the Arduino IDE.
2. Confirm the TB6612FNG `STBY` pin is wired to `5V` (VCC).
3. Select **Arduino UNO** and click **Upload** (`HC-05` uses `D11`/`D3`, so `D0`/`D1` USB upload stays clear; avoid pressing the `D1` Wipe button while USB is active).

### 3. Open the Telemetry Dashboard
1. Open `dashboard/index.html` in **Chrome**, **Edge**, or **Opera**.
2. Click **Connect Serial / BT**, choose `9600` baud, and select your USB port, paired `HC-05` SPP device, or `/dev/rfcomm0` on Linux:
   ```bash
   # On Linux, after pairing HC-05 (PIN 1234) in bluetoothctl:
   sudo rfcomm bind 0 <HC05_MAC> 1
   sudo chmod 666 /dev/rfcomm0
   ```
3. Without hardware attached, click **Run Simulator** to run the 2D `400 x 400 cm` arena and complementary raycast physics in the browser.

## LED & Button Quick Reference
- **Boot Flash:** Yellow (`0.5s`) when a valid Q-table is loaded from EEPROM (`epsilon = 0`); Red (`0.5s`) when starting fresh (`epsilon = 1.0`).
- **Proximity LEDs:** Green when both sides are Far/Medium (`> 75 cm`), Red when both sides are Critical (`<= 40 cm`), Yellow for mixed or Close states.
- **Buttons:** Save (`D12`) blinks Green 3 times; Wipe (`D1`) clears EEPROM and blinks Red 3 times.

## Roadmap
- [x] **v1.0 Autonomous Q-Learning Mode:** 16-state onboard RL agent, complementary sweeping ultrasonics, TB6612FNG calibration, EEPROM persistence, and Web Serial dashboard.
- [ ] **v2.0 Dual-Mode RC Switch:** Bluetooth mode toggle (`Autonomous` vs `Manual RC`), drive command parser (`F/B/L/R/S`), and RC pad activation in `dashboard/index.html`.

## Team
- **Fade0087** ([@Fade0087](https://github.com/Fade0087)): Embedded firmware, circuit architecture, Web Serial dashboard, documentation
- **srijasadhu19-max** ([@srijasadhu19-max](https://github.com/srijasadhu19-max)): Chassis assembly, sensor mounts, physical prototyping
- **Lord-Fool** ([@Lord-Fool](https://github.com/Lord-Fool)): Hardware wiring, power distribution, field testing
