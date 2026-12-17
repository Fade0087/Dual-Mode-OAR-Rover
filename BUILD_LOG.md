# Engineering Build Log

Chronological notes on the design, firmware, hardware assembly, and calibration of the Convertible Dual-Mode OAR & RC Rover.

## Days 1-4: Problem Definition & System Concept
- Chose an onboard 16-state by 4-action tabular Q-learning agent so the rover adapts to obstacles on an Arduino UNO (`256 bytes` for the Q-table out of `1,024 bytes` of EEPROM) without needing a Raspberry Pi or Jetson.
- Planned the dual-mode roadmap to add manual Bluetooth RC switching later.

## Days 5-6: Bill of Materials & Power Rails
- Finalized the 21-item BOM totaling Rs. 3,408 (Rs. 2,738 for electronics and wiring, Rs. 670 for mounts and tools).
- Separated the battery motor rail from a regulated `5.0V` logic rail (`LM2596` buck converter) with a common ground to prevent brownout resets during pivot turns.

## Days 7-10: Pinout Schematics & Chassis Measurements
- Mapped all Uno pins before wiring: Left motor (`PWMA=D5`, `AIN1=D2`, `AIN2=D4`), Right motor (`PWMB=D6`, `BIN1=D7`, `BIN2=D8`), Servos (`L=D9`, `R=D10`), HC-05 (`RX=D11`, `TX=D3`), Ultrasonic sensors (`u1=A0/A1`, `u2=A2/A3`), Save (`D12`), Wipe (`D1`), and LEDs (`R=A5`, `Y=D13`, `G=A4`).
- Measured the physical chassis (`27 x 16 cm`, `11.1 cm` wheelbase, `15.5 cm` track, `15.69 cm` center-pivot spin radius, `13.35 cm` sensor height above ground, `6.7 cm` echo-to-echo spacing) in `docs/carDimensions.md`.

## Days 11-20: Non-Blocking Firmware & Telemetry Console
- Built the `millis()`/`micros()` state machines for ultrasonic ranging, `40 ms` inter-sensor cross-talk gaps, servo stepping, button debouncing, LED blinking, and `350 ms` Q-learning updates.
- Added optimistic Q-table initialization (`5.0`), symmetric left-right mirror updates (`0.5 * alpha`), per-state epsilon decay (`1.0 -> 0.05`), and EEPROM persistence.
- Built `dashboard/index.html` using the Web Serial API with a 3D digital twin, Q-matrix heatmap, live oscilloscope, and timeline scrubber.

## Days 21-29: Assembly, Calibration & Driver Upgrade
- Assembled the 4WD chassis, power distribution rails, `220 ohm` LED resistors, and servo-mounted HC-SR04 brackets, then routed wires clear of the wheels and servo arcs.
- Switched the servo sweep from mirrored (`0-90` / `180-90`) to complementary (`0-90 deg` left, `90-180 deg` right) with a `55 ms` settle stage (`stSettle`) so the forward direction stays covered and sensors never ping mid-swing.
- Fixed stale-obstacle lag by lowering `hysteresisHold` to `150 ms`, tuning `sectorExpiryMs` to `950 ms` (just above the `~930 ms` one-way sweep), clearing sector timestamps on pivot/reverse, and adding a 4-byte `0x41494F52` EEPROM magic header.
- Updated the motor stage from the BJT `L298N` to a MOSFET `TB6612FNG` (`STBY -> 5V`, active short-brake on stop, `ds = 125`, `ts = 150`) and recalibrated distance bands (`115 / 75 / 40 cm`) and the browser simulator's `400 x 400 cm` 2D raycast arena to match the physical rover.
