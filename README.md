# Dual-Mode OAR Rover

**An Arduino-based obstacle-avoiding rover that uses Q-learning to improve its movement decisions.** It also includes a browser dashboard for live sensor and learning data. A manual Bluetooth RC mode is planned for a future version.

> **Project status:** The autonomous Q-learning version (v1.0) is the current implementation. The Autonomous ↔ Manual RC mode (v2.0) is a planned feature, not part of the current working release.

**OAR** means **Obstacle-Avoiding Rover**.

---

## Start here

You do not need to know robotics to understand this project. Follow the guides in order:

1. **[Start Here: Build Guide](docs/START_HERE.md)** — what the rover does and the full beginner workflow.
2. **[Parts and Tools](docs/bom.md)** — what each component does and what you need.
3. **[Wiring Reference](docs/wiring.md)** — firmware pin assignments and the wiring information that still needs owner verification.
4. **[Upload and Run the Software](docs/START_HERE.md#5-upload-the-firmware)** — upload the Arduino program and open the dashboard.
5. **[Troubleshooting](docs/TROUBLESHOOTING.md)** — checks for common problems.
6. **[Technical Architecture](docs/architecture.md)** — the engineering details behind the rover.

**Important before building:** the firmware pin map has been checked against the current Arduino sketch, but the repository does not yet contain one verified, complete power-wiring schematic for the current TB6612FNG version. Read the wiring page's verification notes and have the project owner confirm the final as-built power diagram before connecting the battery.

---

## What does the rover do?

Think of the rover as a small car that looks around before choosing where to move.

- Two ultrasonic sensors measure the distance to objects on the left and right.
- Two small servo motors move the sensors so they can scan different directions.
- The Arduino groups the distance readings into four simple levels: **Far**, **Medium**, **Close**, and **Critical**.
- A small Q-learning program chooses one of four actions: move forward, turn right, turn left, or reverse.
- After an action, the program checks the new sensor readings and updates its action-value table (the **Q-table**).
- The browser dashboard can display live readings and learning data. In the checked firmware, telemetry and commands use the HC-05 SoftwareSerial link on Arduino D11/D3 at 9600 baud. The sketch does not send telemetry through the UNO USB serial interface, so direct USB dashboard streaming is not verified. Its 2D simulator can be used without the physical rover.

### Is this a neural network or a cloud AI system?

No. The current version uses **tabular Q-learning** directly on the Arduino UNO. It stores values in a small table; it does not require a cloud service, a Raspberry Pi, a Jetson board, or a neural network.

The first run starts in exploration mode. When a valid saved Q-table is loaded on a later boot, the firmware switches to exploitation mode and uses the saved values to choose actions.

---

## Current features

| Feature | Current status | What it means |
|---|---|---|
| Autonomous obstacle avoidance | Implemented in v1.0 | The rover selects movement actions using its Q-table. |
| Two sweeping ultrasonic sensors | Implemented in firmware | The left and right sensors scan complementary parts of the forward area. |
| Q-learning on Arduino UNO | Implemented in firmware | A 16-state, 4-action table is updated by the rover. |
| EEPROM save/load | Implemented in firmware | A saved Q-table can be retained after power is removed. |
| HC-05 Bluetooth serial link | Firmware support present | SoftwareSerial uses D11 (Arduino RX) and D3 (Arduino TX) at 9600 baud. |
| Browser telemetry dashboard | Present in repository | Displays live data when a supported serial connection is available. |
| 2D browser simulator | Present in dashboard | Lets you explore the visual simulator without the physical robot. |
| Manual RC driving mode | Planned for v2.0 | Do not expect the current v1.0 firmware to provide the RC mode. |

This is an experimental student robotics prototype. It is not a safety-rated navigation system and should not be relied on to prevent collisions in uncontrolled environments.

---

## Project at a glance

| Item | Current project information |
|---|---|
| Controller | Arduino UNO (ATmega328P) |
| Motor driver in current firmware | TB6612FNG |
| Drive | 4WD wheeled chassis |
| Distance sensors | 2 × HC-SR04 ultrasonic sensors |
| Sensor movement | 2 × SG90-style micro servos |
| Bluetooth module | HC-05 (used by the current firmware telemetry/command path) |
| Power conversion | LM2596 buck converter is listed for the regulated logic supply; final power wiring must be confirmed |
| Firmware baud rate | 9600 baud |
| Dashboard | `dashboard/index.html` |
| Main firmware | `firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino` |

For exact quantities and notes, see [Parts and Tools](docs/bom.md). For exact signal pins, see [Wiring Reference](docs/wiring.md).

---

## Repository map

```text
Dual-Mode-OAR-Rover/
├── dashboard/
│   └── index.html                 # Browser dashboard and 2D simulator
├── docs/
│   ├── START_HERE.md              # Beginner build and setup guide
│   ├── bom.md                     # Bill of materials, roles, and missing specifications
│   ├── wiring.md                  # Firmware pin map and wiring notes
│   ├── architecture.md            # Q-learning and firmware design
│   ├── TROUBLESHOOTING.md         # Common checks
│   ├── TESTING.md                 # Repeatable test checklist and results template
│   ├── carDimensions.md           # Measured chassis and sensor geometry
│   └── images/                    # Add verified build photos and diagrams here
├── firmware/
│   └── v1_autonomous_oar/
│       └── AI_OAR_4X4_16_STATE.ino
├── BUILD_LOG.md                   # Development history
├── CONTRIBUTING.md                # How to contribute changes
├── OWNER_REVIEW_NOTES.txt          # Exact questions the owner should resolve
└── README.md
```

---

## Before you build

Please read these points first:

- Use the **TB6612FNG** motor-driver version described by the current firmware. Older project notes still mention the L298N and must not be used as the wiring authority.
- The current firmware assigns HC-05 SoftwareSerial receive to Arduino **D11** and transmit to **D3**. The HC-05 TXD/RXD connections cross over; see the wiring page. **OWNER REVIEW REQUIRED — OR-04 and OR-06:** confirm the exact module voltage requirements and the supported dashboard connection path.
- The Wipe button is assigned to **D1**, which is also the Arduino UNO hardware UART TX pin. **OWNER REVIEW REQUIRED — OR-05:** confirm the physical wiring and the effect of this shared pin before a beginner follows the diagram.
- The exact battery-cell model, chemistry, capacity, configuration, and final motor-driver power connections are not fully specified. **OWNER REVIEW REQUIRED — OR-01 and OR-02:** do not guess them.
- The old BOM contains an L298N price and an old total. **OWNER REVIEW REQUIRED — OR-07:** confirm the current parts list and cost before publishing a purchase-ready BOM.

**Power safety:** disconnect power before changing wiring. Keep the wheels clear of the table during the first motor checks. Have an experienced person verify the battery, converter, driver, and common-ground wiring before powering the assembled rover. Do not connect an unidentified battery pack to the circuit.

---

## Software requirements

- Arduino IDE
- Arduino UNO board support
- A USB data cable for uploading the firmware
- A modern browser with Web Serial support (the existing README identifies Chrome and Edge)

The sketch includes the standard Arduino `Servo`, `EEPROM`, and `SoftwareSerial` libraries. The dashboard is a local HTML file.

---

## How to run the project

1. Follow [Start Here](docs/START_HERE.md) and confirm the hardware wiring with the project owner.
2. Open `firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino` in Arduino IDE.
3. Select **Arduino UNO** and the correct USB port, then upload the sketch.
4. Open `dashboard/index.html` in a supported browser.
5. For live telemetry with the checked firmware, use the HC-05 serial link at **9600 baud**. The onboard USB connection is used for programming; USB telemetry needs separate firmware support and testing. Alternatively, choose **Run Simulator** to explore the 2D simulator without hardware.

The detailed steps and first-run checklist are in [Start Here](docs/START_HERE.md).

---

## Technical highlights

- **16 states × 4 actions:** two sensor-side distance bands create 16 possible states; the agent can choose four movement actions.
- **On-board Q-learning:** the firmware uses a Bellman-style Q-value update with learning rate `α = 0.2` and discount factor `γ = 0.8`.
- **State-based exploration:** exploration is reduced separately for each state, with a minimum ε of `0.05` during a fresh learning session.
- **Mirrored updates:** a half-rate update is applied to the left-right mirrored state/action pair.
- **EEPROM persistence:** the 256-byte Q-table is stored with a 4-byte validation marker.
- **Sensor filtering:** distance bands use hysteresis, and sector readings expire so old obstacle readings do not remain indefinitely.
- **Telemetry:** the firmware sends distances, state, action, reward, ε, and the four current-state Q-values.

The complete explanation is in [Technical Architecture](docs/architecture.md).

---

## What is still missing from the public documentation?

The project is under active development. The next documentation improvements should include:

1. A verified, labelled circuit diagram for the current TB6612FNG build.
2. Clear photos of the assembled rover, sensor mounts, wiring, and dashboard.
3. Exact battery-pack specifications and a verified power-distribution diagram.
4. A confirmed current BOM and current build-cost total.
5. Repeatable test results, including the test surface, obstacle layout, trial count, and observed outcomes.
6. A license selected by the repository owner. No license should be assumed until the owner adds one.

See [Review Before Merge](REVIEW_BEFORE_MERGE.md) for the short checklist and [OWNER_REVIEW_NOTES.txt](OWNER_REVIEW_NOTES.txt) for the exact open questions, affected sections, and evidence needed to close them. These are explicit review items, not confirmed faults.

---

## Team

| Contributor | Project role |
|---|---|
| Fade0087 | Embedded firmware, circuit architecture, Web Serial dashboard, and documentation |
| srijasadhu19-max | Chassis assembly, sensor mounts, and physical prototyping |
| Lord-Fool | Hardware wiring, power distribution, and field testing |

---

## Contributing

Improvements are welcome. Read [CONTRIBUTING.md](CONTRIBUTING.md), create a separate branch, and open a pull request to `main`. Documentation changes should be checked against the current firmware and the actual assembled hardware.

## License

A license has not yet been identified in the repository. Please check with the repository owner before reusing or redistributing the project.
