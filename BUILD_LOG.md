# Build Log

How we built this rover from scratch over 11 days—from our first brainstorming session to wiring up the physical hardware.

## Day 1 — Choosing the Problem & Our Approach
- **Problem Statement:** Most obstacle-avoidance robots that actually use AI rely on expensive boards like a Raspberry Pi or Jetson. Cheap Arduino robots almost always just run hardcoded `if-else` distance rules.
- **Our Goal:** Build a genuinely affordable, self-learning rover using a standard Arduino UNO by fitting a sub-kilobyte reinforcement learning model (a 16-state × 4-action Q-table, taking just 256 bytes) directly onto the chip and saving what it learns in EEPROM.

## Days 2 & 3 — Planning the Parts List
- Listed every component needed to keep the build budget-friendly while still giving the rover proper sensing and power stability.
- Finalized the core hardware: Arduino UNO, 2-wheel differential chassis (`27 × 16 cm`), L298N motor driver, two HC-SR04 ultrasonic sensors mounted on SG-90 micro servos, an HC-05 Bluetooth module, an LM2596 buck converter for clean `5V` power, plus tactile Save/Wipe buttons and Red/Yellow/Green status LEDs.

## Day 4 — Paper Schematics & Starting the Code
- Mapped out every single wire and pin assignment on paper first so we wouldn't run into pin conflicts later (like keeping hardware `D0`/`D1` free by putting HC-05 on `D5`/`D6` and using `D1` for the Wipe button).
- Started writing the non-blocking Arduino firmware (`millis()` and `micros()` timers instead of `delay()`) so sensor sweeping, motor control, and Q-learning updates could run together smoothly.

## Days 4 & 5 — Writing Firmware & Finalizing the Chassis Layout
- Built out the 16-state Q-learning logic, optimistic Q-table initialization, symmetric left-right mirror learning, and reward shaping calibrated to our chassis size (`110 cm`, `65 cm`, and `35 cm` distance bands).
- Decided where each board, battery cell, servo bracket, and mini breadboard would sit on the chassis so weight stayed balanced and wires could reach cleanly.

## Day 7 — Completing the Core Code
- Finished the main firmware (`AI_OAR_4X4_16_STATE.ino`), including `0°–90°` mirrored servo sweeps split into three `30°` zones per side, EEPROM save/wipe functions, LED status indicators, and `9600`-baud Bluetooth telemetry output.

## Day 8 — Mechanical Assembly & Mounting Components
- Attached the motors, wheels, battery holder, L298N driver, LM2596 buck converter, Arduino UNO, and servo-mounted ultrasonic brackets onto the chassis, completing the physical build of the car.

## Days 9 & 10 — Real-World Wiring & Connections
- Connected all power rails, common grounds, motor control pins, ultrasonic triggers/echoes, servo signal wires, HC-05 pins, pushbuttons, and LEDs with `220 Ω` resistors onto the physical chassis and mini breadboard.

## Day 11 — Cleaning Up & Organizing the Wiring
- Routed, shortened, and secured loose jumper wires around the frame so nothing gets caught in the wheels or snags while the servos sweep back and forth.
