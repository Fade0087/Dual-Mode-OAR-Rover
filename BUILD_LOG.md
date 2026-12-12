# Engineering Build Log

Chronological log of the design, firmware development, hardware assembly, and testing milestones for the **Convertible Dual-Mode OAR & RC Rover**.

## Days 1–4 — Problem Definition & System Concept
- **Problem Statement:** Replaced rigid, hardcoded `if-else` obstacle-avoidance rules with a genuine onboard Reinforcement Learning agent that runs on an affordable microcontroller instead of an expensive single-board computer.
- **Core Architecture:** Designed a sub-kilobyte `16 × 4` Tabular Q-Learning model (`256 bytes` total, using 25% of the Arduino UNO's `1,024-byte` EEPROM) paired with dual sweeping ultrasonic sensors and a convertible roadmap for manual RC control.

## Days 5–6 — Bill of Materials & Power Rail Planning
- **BOM Finalization:** Finalized the 21-item hardware and prototyping inventory totaling **₹3,408** (`₹2,738` for electronics and wiring + `₹670` for mounts, brackets, and assembly tools).
- **Power Stability Design:** Planned a dual-rail power architecture separating the `12V` 3-cell battery motor drive (`L298N`) from a regulated `5.0V` logic rail (`LM2596` DC-DC buck converter) with a shared common ground to prevent brownout resets during high-torque pivot turns.

## Days 7–10 — Pinout Schematics & Threshold Calibration
- **Pin Mapping:** Drafted complete pinout schematics on paper before wiring, assigning HC-05 Bluetooth to `SoftwareSerial` (`RX = D6`, `TX = D5` at `9600` baud) so hardware UART `D1` stays free for the physical Wipe pushbutton (`Save` on `D12`, `R/Y/G` status LEDs on `A5`/`D13`/`A4`).
- **Spatial Calibration:** Calibrated the four distance bands (`> 110 cm` Far, `66–110 cm` Medium, `36–65 cm` Close, and `≤ 35 cm` Critical) to match the `27 × 16 cm` chassis footprint and `31.38 cm` swept spin diameter (`15.69 cm` spin radius).

## Days 11–20 — Non-Blocking Firmware & Telemetry Console
- **Core Firmware (`main.ino`):** Implemented the zero-`delay()` `millis()`/`micros()` state machines, `0°–90°` mirrored servo sweeps (`15°` steps, `540 ms` one-way), `40 ms` inter-sensor cross-talk gap (`u1U2Gap`), `1200 ms` 3-sector memory expiry, and `250 ms` anti-jitter hysteresis hold (kept strictly below the `350 ms` action step).
- **Q-Learning & EEPROM:** Built optimistic initialization (`5.0`), symmetric mirror-state updates (`0.5 × α`), per-state epsilon decay (`1.0 → 0.05`), and one-button EEPROM Save/Wipe persistence.
- **Dashboard (`dashboard/index.html`):** Built the browser-based Web Serial API console with live sonar radar, `16 × 4` Q-Matrix heatmap, dual-channel oscilloscope, and offline simulator mode.

## Days 21–28 — Mechanical Assembly & Breadboard Wiring
- **Chassis Integration:** Mounted the DC gear motors, wheels, 3-cell battery holder, `L298N` driver, `LM2596` buck converter, Arduino UNO, and dual servo-mounted `HC-SR04` brackets (`13.35 cm` sensor height above ground, `6.7 cm` center-to-center spacing) onto the `27 × 16 cm` deck.
- **Circuit Wiring:** Wired the `5V`/ground distribution rails on the mini breadboard, connected all motor PWM/direction lines (`D2`–`D4`, `D7`–`D8`, `D11`), and installed the `220 Ω` current-limiting resistors for the Red, Yellow, and Green LEDs.

## Days 28–29 — Cable Management & Bench Verification
- **Wire Routing:** Shortened, bundled, and secured loose jumper wires around the chassis frame so nothing snags in the wheels or restricts the `0°–90°` sweeping servo arcs.
- **Timing & Memory Verification:** Verified the non-blocking timing hierarchy (`40 ms` gap → `250 ms` hysteresis → `350 ms` action step → `540 ms` one-way sweep → `1200 ms` sector TTL) and confirmed `768 bytes` of EEPROM remain free alongside the `256-byte` Q-table.
