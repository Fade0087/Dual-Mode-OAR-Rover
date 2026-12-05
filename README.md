# Convertible AI-Powered OAR & RC Rover

![Status](https://img.shields.io/badge/Status-v1.0%20Autonomous%20Active-yellow)
![Next Phase](https://img.shields.io/badge/Roadmap-RC%20Mode%20Switch-blue)
![MCU](https://img.shields.io/badge/MCU-Arduino%20UNO-00979D)
![Algorithm](https://img.shields.io/badge/RL-Tabular%20Q--Learning%20(16x4)-blueviolet)
![Telemetry](https://img.shields.io/badge/Console-Web%20Serial%20API-06b6d4)

> A mobile robot that learns to navigate around obstacles on its own using tabular Q-learning on an Arduino UNO, paired with a live browser-based telemetry console—currently being expanded into a dual-mode platform that switches between Autonomous AI navigation and manual RC control.

![AI-Powered OAR Dashboard & Prototype](docs/images/PreConnections1.jpeg)
![AI-Powered OAR Dashboard & Prototype](docs/images/PostConnection1.jpeg)

## What This Project Does
Most beginner obstacle-avoidance robots rely on hardcoded `if-else` rules (e.g., *"if distance < 20 cm, turn left"*). **AI-Powered OAR** runs a **16-state × 4-action Q-Learning agent** directly on an Arduino UNO.

Instead of following fixed rules, the robot starts with zero knowledge of its surroundings, explores different movements (forward, pivot left, pivot right, reverse), and learns which actions keep it clear of obstacles based on rewards and penalties. Once it learns a reliable policy, you can save the Q-table to the Arduino's EEPROM with a physical button press so it retains its behavior across reboots.

### Key Features
- **Dual Sweeping Sonar:** Two servo-mounted HC-SR04 sensors sweep `0°–180°` in opposite arcs, splitting each side into three `60°` zones (`0°–60°`, `60°–120°`, `120°–180°`) and tracking the closest obstacle per side.
- **Non-Blocking Control Loop:** Sensor pinging, servo movement, button debouncing, LED updates, and Q-table updates all run on `millis()` / `micros()` timers—zero `delay()` calls freeze the loop while waiting for echoes.
- **Anti-Jitter Hysteresis:** Ultrasonic sensors occasionally drop a false "clear" reading on angled surfaces. The state filter reacts immediately when an obstacle gets closer, but waits `500 ms` before downgrading a danger state.
- **Onboard Save & Wipe:** Pressing **Save** (`D12`) writes the `16 × 4` Q-table (`256 bytes`) to EEPROM so the robot boots straight into exploitation mode ($\epsilon = 0$). Pressing **Wipe** (`D3`) clears EEPROM and restarts training.
- **Live Browser Console:** Opening `dashboard/index.html` in Chrome or Edge connects directly to the robot over USB or Bluetooth (`HC-05`) via the Web Serial API—showing live sonar blips, Q-values, an oscilloscope trace, and a timeline scrubber to replay past frames.

## Hardware & Documentation
- **[`docs/wiring.md`](docs/wiring.md)** — Complete Arduino UNO pinout, LM2596 power distribution diagram, and pre-power checks
- **[`docs/bom.md`](docs/bom.md)** — Full itemized Bill of Materials (21 components and tools) and cost breakdown
- **[`docs/architecture.md`](docs/architecture.md)** — 16-state encoding math, Bellman update rules, reward shaping, and serial frame format
- **[`BUILD_LOG.md`](BUILD_LOG.md)** — Chronological engineering log of hardware assembly, parameter tuning, and bug fixes

## Running the Project

### 1. Clone the Repo
```bash
git clone https://github.com/Fade0087/Dual-Mode-OAR-Rover.git
cd Dual-Mode-OAR-Rover
```

### 2. Upload the Arduino Sketch
1. Open `firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino` in the Arduino IDE.
2. If an HC-05 Bluetooth module is wired to `D0`/`D1`, unplug it before uploading over USB.
3. Select **Arduino UNO** and click **Upload**.

### 3. Open the Telemetry Dashboard
1. Open `dashboard/index.html` in **Chrome**, **Edge**, or **Opera** (Firefox and Safari do not support the Web Serial API).
2. Click **Connect Serial / BT**, pick `9600 Baud`, and select your serial port.
3. If the robot is not plugged in, click **Run Simulator** in the top bar to test the live radar, Q-matrix, and oscilloscope with simulated sensor data.

## LED & Button Quick Reference
- **Boot Flash:**
  - **Yellow (`0.5s`):** Loaded saved Q-table from EEPROM ($\epsilon = 0$)
  - **Red (`0.5s`):** Starting fresh exploration ($\epsilon = 1.0$)
- **Proximity LEDs:**
  - **Green:** Clear (`> 100 cm`)
  - **Yellow:** Close (`60–100 cm`) or one side Critical
  - **Red:** Both sides Critical (`≤ 60 cm`)
- **Buttons:**
  - **Save (`D12`):** Blinks Green 3×
  - **Wipe (`D3`):** Blinks Red 3×

## Roadmap
- [x] **v1.0 — Autonomous Q-Learning Mode:** 16-state onboard RL agent, dual sweeping ultrasonics, EEPROM persistence, and Web Serial telemetry dashboard.
- [ ] **v2.0 — Convertible Dual-Mode Operation (In Progress):**
- [ ] Bluetooth mode switch to toggle cleanly between **Autonomous AI Mode** and **Manual RC Mode**.
- [ ] Wireless serial/Bluetooth drive command parser (`F/B/L/R/S`) for real-time manual control.
- [ ] Dashboard RC control pad integration in `dashboard/index.html`.

## Team & Contributions
- **Fade0087** ([@Fade0087](https://github.com/Fade0087)) — Embedded C firmware (`16x4` Q-learning), circuit architecture, Web Serial dashboard, technical documentation
- **srijasadhu19-max** ([@srijasadhu19-max](https://github.com/srijasadhu19-max)) — Chassis assembly, sensor mounts, physical prototyping
- **Lord-Fool** ([@Lord-Fool](https://github.com/Lord-Fool)) — Hardware wiring, power distribution setup, field testing
