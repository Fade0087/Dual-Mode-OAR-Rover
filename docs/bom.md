# Bill of Materials (BOM) — Parts and Tools

Hardware, electronics, and prototyping inventory for the **Dual-Mode OAR Rover**.

> **Historical pricing note:** The INR cost figures below come from the original L298N-era build (**₹3,408** total). The current firmware uses a **TB6612FNG** motor driver and adds an **HC-05** Bluetooth module, with the Wipe button moved from `D3` to `D1`. Verify exact module variants, quantities, and current prices before ordering.

## Main electronics and movement

| Sl. No. | Component | Qty | Historical Unit Cost (INR) | Historical Total (INR) | Role / Notes |
| :---: | --- | :---: | :---: | :---: | --- |
| 1 | **Arduino UNO** (ATmega328P) | 1 | ₹550 | ₹550 | Main microcontroller (16 MHz, 1 KB EEPROM). |
| 2 | **4WD Car Chassis Kit** | 1 kit | ₹750 | ₹750 | Chassis frame, DC gear motors, and wheels. |
| 3 | **TB6612FNG Motor Driver** | 1 | TBD (was ₹210 L298N) | TBD | Dual MOSFET motor driver used by the current firmware. Confirm exact breakout pin labels and `STBY → 5 V` wiring. |
| 4 | **HC-SR04 Ultrasonic Sensor** | 2 | ₹120 | ₹240 | Left (`u1`) and right (`u2`) obstacle ranging. |
| 5 | **SG90-style Micro Servo** | 2 | ₹160 | ₹320 | Sweeps each ultrasonic sensor (`0°–90°` left, `90°–180°` right). |
| 6 | **HC-05 Bluetooth Module** | 1 | TBD | TBD | Wireless serial telemetry/commands at `9600` baud (`D11` RX / `D3` TX). Check RXD logic-level requirements. |
| 7 | **LM2596 DC-DC Buck Converter** | 1 | ₹100 | ₹100 | Steps battery voltage down to regulated `5 V` logic rail. Measure output before connecting logic. |
| 8 | **Battery Cells** | 3 | ₹70 | ₹210 | Primary power source (confirm exact chemistry, capacity, and configuration). |
| 9 | **Battery Holder** | 1 | ₹40 | ₹40 | 3-cell battery mount (match to actual battery pack). |

## Controls, indicators, and wiring

| Sl. No. | Component | Qty | Historical Unit Cost (INR) | Historical Total (INR) | Role / Notes |
| :---: | --- | :---: | :---: | :---: | --- |
| 10 | **Tactile Pushbutton** | 2 | ₹10 | ₹20 | EEPROM Save (`D12`) and Wipe (`D1`). |
| 11 | **LEDs (Red, Yellow, Green)** | 3 | ₹3 | ₹9 | Proximity & EEPROM status indicators (`A5`, `D13`, `A4`). |
| 12 | **220 Ω Resistor** | 3 | ₹3 | ₹9 | Current-limiting resistors for RYG LEDs. |
| 13 | **Mini Breadboard** | 1 | ₹50 | ₹50 | Power bus & signal distribution. |
| 14 | **Male-to-Male Jumper Wires** | 20 | ₹3 | ₹60 | Breadboard-to-Arduino connections. |
| 15 | **Male-to-Female Jumper Wires** | 20 | ₹3 | ₹60 | Sensor, servo, and motor-driver connections. |
| 16 | **Hookup Wire (Loose)** | 8 | ₹5 (×2m) | ₹10 | Power rail & chassis extensions. |

## Mounting and tools

| Sl. No. | Component / Tool | Qty | Historical Cost (INR) | Purpose |
| :---: | --- | :---: | :---: | --- |
| 17 | **Ultrasonic Sensor Bracket** | 2 | ₹80 | Mounts HC-SR04 sensors to the servos (`₹40 × 2`). |
| 18 | **Hot Glue & Sticks** | 1 set | ₹315 | Hot Glue Gun + Glue Stick (`₹200 + ₹115`). |
| 19 | **Double-Sided Tape** | 1 | ₹20 | Secures breadboard, buck converter, and UNO. |
| 20 | **Electrical Insulation Tape** | 1 | ₹15 | Wire insulation & strain relief. |
| 21 | **Paper Cutter** | 1 | ₹40 | Chassis & cable trimming (use with supervision). |
| 22 | **Digital Multimeter** | 1 | ₹200 | Continuity checks & LM2596 voltage calibration. |

---

## Historical Cost Summary (Original L298N Build)
- **Electronics, Power & Wiring Subtotal:** ₹2,738
- **Mounts, Tools & Assembly Consumables:** ₹670
- **Historical Total Build Cost:** **₹3,408** (excludes TB6612FNG price delta and HC-05 module; update once current receipts are recorded).

## Power and handling note

Do not select or connect a battery based only on the phrase "12 V" in an older note. Verify the exact battery pack, LM2596 output voltage, motor-driver supply pins, and common ground before applying power. Disconnect power before changing connections.
