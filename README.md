# Dual-Mode OAR Rover

![Status](https://img.shields.io/badge/Status-v1.0%20Autonomous%20Active-yellow)
![Next Phase](https://img.shields.io/badge/Roadmap-RC%20Mode%20Switch-blue)
![MCU](https://img.shields.io/badge/MCU-Arduino%20UNO-00979D)
![Algorithm](https://img.shields.io/badge/RL-Tabular%20Q--Learning%20(16x4)-blueviolet)
![Telemetry](https://img.shields.io/badge/Console-Web%20Serial%20API-06b6d4)

**An Arduino-based obstacle-avoiding rover that uses tabular Q-learning to improve its movement decisions.** It also includes a browser dashboard for live sensor and learning data. A manual Bluetooth RC mode is planned for v2.0.

> **Project status:** The autonomous Q-learning version (v1.0) is the current implementation. The Autonomous ↔ Manual RC mode (v2.0) is a planned feature, not part of the current working release.

**OAR** means **Obstacle-Avoiding Rover**.

![AI-Powered OAR Prototype Before Wiring](docs/images/PreConnections1.jpeg)
![AI-Powered OAR Prototype Wired](docs/images/PostConnection1.jpeg)

---

## Start here

You do not need to know robotics to understand this project. Follow the guides in order:

1. **[Start Here: Build Guide](docs/START_HERE.md)** — what the rover does and the full beginner workflow.
2. **[Parts and Tools](docs/bom.md)** — what each component does and what you need.
3. **[Wiring Reference](docs/wiring.md)** — current TB6612FNG firmware pin assignments and safety notes.
4. **[Upload and Run the Software](docs/START_HERE.md#5-upload-the-firmware)** — upload the Arduino program and open the dashboard.
5. **[Troubleshooting](docs/TROUBLESHOOTING.md)** — checks for common problems.
6. **[Testing Log](docs/TESTING.md)** — repeatable test checklist and record template.
7. **[Technical Architecture](docs/architecture.md)** — the engineering details behind the rover.

> **Important before building:** the firmware pin map matches the current Arduino sketch, but a single verified as-built power schematic for the TB6612FNG build is still to be added. Verify battery voltage, LM2596 `5 V` output, `STBY` wiring, and common ground before powering the rover.

---

## Does this use a neural network or cloud AI?

No. The current version uses **tabular Q-learning** directly on the Arduino UNO (`16 × 4` table). It does not require a cloud service, a Raspberry Pi, a Jetson board, or a neural network.

The first run starts in exploration mode. When a valid saved Q-table is loaded on a later boot, the firmware switches to exploitation mode (`ε = 0`) and uses the saved values to choose actions.

---

## Current features

| Feature | Current status | What it means |
|---|---|---|
| Autonomous obstacle avoidance | Implemented in v1.0 | The rover selects movement actions using its Q-table. |
| Two sweeping ultrasonic sensors | Implemented in firmware | Left (`0°–90°`) and right (`90°–180°`) sensors scan complementary arcs. |
| Q-learning on Arduino UNO | Implemented in firmware | A 16-state, 4-action table is updated every `350 ms`. |
| EEPROM save/load | Implemented in firmware | A saved Q-table (`260 bytes` with 4-byte `AIOR` header) persists across reboots. |
| HC-05 Bluetooth serial link | Firmware support present | `SoftwareSerial` uses `D11` (RX) and `D3` (TX) at `9600` baud. |
| Browser telemetry dashboard | Present in repository | Displays live data over Web Serial (HC-05 SPP). |
| 2D browser simulator | Present in dashboard | Lets you run a `400 × 400 cm` raycast arena without physical hardware. |
| Manual RC driving mode | Planned for v2.0 | Not yet implemented in v1.0 firmware. |

---

## Project at a glance

| Item | Current project information |
|---|---|
| Controller | Arduino UNO (ATmega328P) |
| Motor driver in current firmware | TB6612FNG |
| Drive | 4WD wheeled chassis (`27 × 16 cm`, `15.69 cm` swept spin radius) |
| Distance sensors | 2 × HC-SR04 ultrasonic sensors |
| Sensor movement | 2 × SG90-style micro servos |
| Bluetooth module | HC-05 (`SoftwareSerial` telemetry & commands) |
| Power conversion | LM2596 buck converter (`5 V` logic rail) |
| Firmware baud rate | `9600` baud |
| Dashboard | [`dashboard/index.html`](dashboard/index.html) |
| Main firmware | [`firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino`](firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino) |

For exact quantities and notes, see [Parts and Tools](docs/bom.md). For exact signal pins, see [Wiring Reference](docs/wiring.md).

---

## Repository map

```text
Dual-Mode-OAR-Rover/
├── dashboard/
│   └── index.html                 # Browser dashboard and 2D simulator
├── docs/
│   ├── START_HERE.md              # Beginner build and setup guide
│   ├── bom.md                     # Bill of materials and historical cost breakdown
│   ├── wiring.md                  # Current TB6612FNG firmware pin map
│   ├── architecture.md            # Q-learning math and firmware design
│   ├── TROUBLESHOOTING.md         # Common checks
│   ├── TESTING.md                 # Repeatable test checklist and results template
│   ├── carDimensions.md           # Measured chassis and sensor geometry
│   └── images/                    # Build photos
├── firmware/
│   └── v1_autonomous_oar/
│       └── AI_OAR_4X4_16_STATE.ino
├── BUILD_LOG.md                   # Development history
├── CONTRIBUTING.md                # How to contribute changes
└── README.md
```

---

## Before you build

- Use the **TB6612FNG** motor-driver version described by the current firmware. Older project notes still mention the L298N and must not be used as the wiring authority.
- HC-05 `SoftwareSerial` uses Arduino **`D11` (RX)** and **`D3` (TX)** at `9600` baud (crossed: HC-05 `TXD → D11`, `D3 →` HC-05 `RXD`). Confirm your module's RXD logic-level requirements.
- The Wipe button is assigned to **`D1`**, which is also the Arduino UNO hardware UART TX pin. Avoid pressing it during USB uploads or serial activity.
- The BOM retains historical L298N-era pricing (**₹3,408**); verify exact module variants and current prices before ordering.

**Power safety:** disconnect power before changing wiring. Keep the wheels clear of the table during the first motor checks, and verify battery, LM2596 `5 V` output, motor-driver, and common-ground wiring before applying power.

---

## How to run the project

1. Follow [Start Here](docs/START_HERE.md) and confirm wiring against [Wiring Reference](docs/wiring.md).
2. Open `firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino` in the Arduino IDE (`Servo`, `EEPROM`, and `SoftwareSerial` are built in).
3. Select **Arduino UNO** and the correct USB port, then upload the sketch.
4. Open `dashboard/index.html` in **Chrome**, **Edge**, or **Opera** (Web Serial API required).
5. For live telemetry with the current firmware, click **Connect Serial / BT**, choose **`9600` baud**, and select your paired **HC-05** SPP device (the sketch sends telemetry over `btSerial` on `D11`/`D3`, not over the UNO USB port):
   ```bash
   # On Linux, after pairing HC-05 (PIN 1234) in bluetoothctl:
   sudo rfcomm bind 0 <HC05_MAC> 1
   sudo chmod 666 /dev/rfcomm0
   ```
6. Without hardware attached, click **Run Simulator** to run the 2D `400 × 400 cm` arena and complementary raycast physics in the browser.

---

## LED & Button Quick Reference
- **Boot Flash:** Yellow (`0.5 s`) when a valid Q-table is loaded from EEPROM (`ε = 0`); Red (`0.5 s`) when starting fresh (`ε = 1.0`).
- **Proximity LEDs:** Green when both sides are Far/Medium (`> 75 cm`), Red when both sides are Critical (`<= 40 cm`), Yellow for mixed or Close states.
- **Buttons:** Save (`D12`) blinks Green 3 times; Wipe (`D1`) clears EEPROM and blinks Red 3 times.

---

## Technical highlights

- **16 states × 4 actions:** two sensor-side distance bands (`>115 / 76–115 / 41–75 / ≤40 cm`) create 16 states across 4 actions.
- **On-board Q-learning:** Bellman update with `α = 0.2`, `γ = 0.8`, optimistic init `5.0`, per-state `ε` decay down to `0.05`, and half-rate mirrored updates.
- **EEPROM persistence:** `256`-byte Q-table plus `4`-byte `AIOR` validation header.
- **Sensor filtering:** `150 ms` hysteresis hold and `950 ms` sector expiry (cleared on pivot/reverse).
- **Telemetry:** `TELEMETRY,<distLeftCm>,<distRightCm>,<state>,<action>,<reward>,<epsilon>,<Q0>,<Q1>,<Q2>,<Q3>`.

See [Technical Architecture](docs/architecture.md) for the full breakdown.

---

## Roadmap
- [x] **v1.0 Autonomous Q-Learning Mode:** 16-state onboard RL agent, complementary sweeping ultrasonics, TB6612FNG calibration, EEPROM persistence, and Web Serial dashboard.
- [ ] **v2.0 Dual-Mode RC Switch:** Bluetooth mode toggle (`Autonomous` vs `Manual RC`), drive command parser (`F/B/L/R/S`), and RC pad activation in `dashboard/index.html`.

---

## Team
- **Fade0087** ([@Fade0087](https://github.com/Fade0087)): Embedded firmware, circuit architecture, Web Serial dashboard, documentation
- **srijasadhu19-max** ([@srijasadhu19-max](https://github.com/srijasadhu19-max)): Chassis assembly, sensor mounts, physical prototyping
- **Lord-Fool** ([@Lord-Fool](https://github.com/Lord-Fool)): Hardware wiring, power distribution, field testing

---

## Contributing

Improvements are welcome. Read [CONTRIBUTING.md](CONTRIBUTING.md), create a separate branch, and open a pull request to `main`.

## License

No license file is currently present in the repository. Check with the repository owner before reusing or redistributing the project.
