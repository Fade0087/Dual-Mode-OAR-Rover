# Bill of Materials (BOM) — Parts and Tools

This is a beginner-friendly parts reference. It explains each component in plain language. **It is not yet a purchase-ready shopping list:** several quantities and exact part variants are inherited from an older BOM and need owner confirmation. See `OWNER_REVIEW_NOTES.txt` (OR-02, OR-04, OR-07).

## Main electronics and movement

| Component | Quantity | What it does | Notes |
|---|---:|---|---|
| Arduino UNO (ATmega328P) | 1 | The robot's small computer. It reads the sensors and decides which movement to make. | Current firmware target. |
| TB6612FNG motor driver | 1 listed | Allows the Arduino to control the direction and speed of the DC motors. | **Current firmware driver. OWNER REVIEW REQUIRED — OR-02:** confirm the exact board/module version, pin labels, and STBY arrangement before buying or wiring. |
| 4WD chassis kit with DC gear motors and wheels | 1 kit | Forms the body of the rover and provides its four-wheel movement. | **OWNER REVIEW REQUIRED — OR-03 and OR-07:** record the exact motor model, motor count, and which motors are grouped on each driver channel. |
| HC-SR04 ultrasonic sensor | 2 | Measures how far away an object is by sending sound and listening for its echo. | One is assigned to the left side and one to the right side. |
| SG90-style micro servo | 2 | Turns each ultrasonic sensor so it can scan different directions. | The firmware uses complementary left and right sweeps. |
| HC-05 Bluetooth module | 1 listed | Provides a wireless serial connection for commands and telemetry. | The checked firmware uses SoftwareSerial at 9600 baud. **OWNER REVIEW REQUIRED — OR-04 and OR-06:** confirm the exact breakout-board model, RX input-voltage requirements, and supported dashboard connection route. |
| LM2596 buck converter | 1 listed | Reduces an input voltage to a lower regulated voltage. | The project notes describe a 5 V logic rail. **OWNER REVIEW REQUIRED — OR-01:** confirm what this specific converter powers and the measured output setting in the final build. |
| Battery cells and holder | 3 cells / 1 holder in the old BOM | Supplies power to the rover. | **OWNER REVIEW REQUIRED — OR-01 and OR-07:** exact cell model, chemistry, capacity, configuration, holder, and protection details are not confirmed. Do not use this quantity as a purchase specification. |

## Controls, indicators, and wiring

| Component | Quantity | What it does |
|---|---:|---|
| Tactile pushbutton | 2 | One saves the Q-table; the other clears it and restarts learning. |
| LEDs (red, yellow, green) | 3 | Show the proximity state and save/wipe feedback. |
| 220 Ω resistors | 3 | Limit current through the LEDs. |
| Mini breadboard | 1 | Provides a convenient way to distribute low-voltage connections. |
| Male-to-male jumper wires | 20 in old BOM | Connect boards and breadboard points. |
| Male-to-female jumper wires | 20 in old BOM | Connect modules and sensors. |
| Hookup wire | Listed as 8 lengths in old BOM | Extends power and signal connections where needed. |

## Mounting and tools

| Item | Quantity in old BOM | Purpose |
|---|---:|---|
| Ultrasonic sensor brackets | 2 | Hold the sensors on the servo arms. |
| Hot glue and glue sticks | 1 set | General mounting support. |
| Double-sided tape | 1 | Helps secure lightweight modules. |
| Electrical insulation tape | 1 | Helps protect and bundle wires. |
| Paper cutter | 1 | Listed as an assembly tool; use only with appropriate supervision. |
| Digital multimeter | 1 | Used to check electrical values and continuity during supervised testing. |

## Historical cost note

**OWNER REVIEW REQUIRED — OR-07:** the old BOM records **₹3,408**, including an **L298N** motor driver and prices from the original build. The current firmware uses a **TB6612FNG**, so ₹3,408 is not a verified current build cost. The owner should confirm every quantity and part variant, then update prices from purchase receipts or dated supplier quotations. Until then, treat the old total as historical only.

## Specifications that should be added

**OWNER REVIEW REQUIRED — OR-07:** before this becomes a purchase-ready list, the project owner should fill in:

- Exact 4WD chassis and motor model.
- Exact TB6612FNG module/board version.
- Battery cell model, chemistry, capacity, configuration, and holder type.
- HC-05 board variant and its input-voltage requirements.
- Actual wire lengths and connector types.
- Current price and purchase source for each part.

## Power and handling note

Do not select or connect a battery based only on the phrase “12 V” in an older note. The exact cell pack is not sufficiently specified in the repository. Ask an experienced person to check the battery, buck converter, motor-driver supply, and common ground before applying power. Disconnect power before changing connections.
