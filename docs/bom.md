# Bill of Materials (BOM)

Complete hardware, electronics, and prototyping inventory for the **Convertible AI-Powered OAR & RC Rover**.

## Core Electronics & Actuation

| Sl. No. | Component                         | Qty   | Unit Cost (INR) | Total (INR) | Role / Notes                                         |
| :-----: | :-------------------------------: | :---: | :------------:  | :---------: | :--------------------------------------------------: |
| 1       | **Arduino UNO** (ATmega328P)      | 1     | ₹550            | ₹550        | Main microcontroller (16 MHz, 1 KB EEPROM)           |
| 2       | **Car Chassis Kit**               | 1     | ₹750            | ₹750        | Differential-drive frame, DC gear motors, and wheels |
| 3       | **L298N Motor Driver**            | 1     | ₹210            | ₹210        | Dual H-bridge motor controller                       |
| 4       | **HC-SR04 Ultrasonic Sensor**     | 2     | ₹120            | ₹240        | Left (`u1`) and right (`u2`) obstacle ranging        |
| 5       | **Micro Servo Motor**             | 2     | ₹160            | ₹320        | Sweeps each ultrasonic sensor `0°–180°`              |
| 6       | **LM2596 DC-DC Buck Converter**   | 1     | ₹100            | ₹100        | Steps down battery voltage to regulated rail         |
| 7       | **Battery Cells**                 | 3     | ₹70             | ₹210        | Primary power source                                 |
| 8       | **Battery Holder**                | 1     | ₹40             | ₹40         | 3-cell battery mount                                 |
                                               
## Controls, Indicators & Wiring              
                                              
| Sl. No. | Component                         | Qty   | Unit Cost (INR) | Total (INR) | Role / Notes                                         |
| :-----: | :-------------------------------: | :---: | :-------------: | :---------: | :--------------------------------------------------: |
| 9       | **Tactile Pushbutton**            | 2     | ₹10             | ₹20         | EEPROM Save (`D12`) and Wipe (`D3`) triggers         |
| 10      | **LEDs (Red, Yellow, Green)**     | 3     | ₹3              | ₹9          | Real-time proximity & EEPROM status indicators       |
| 11      | **220 $\Omega$ Resistor**         | 3     | ₹3              | ₹9          | Current-limiting resistors for RYG LEDs              |
| 12      | **Mini Breadboard**               | 1     | ₹50             | ₹50         | Power bus & signal distribution                      | 
| 13      | **Male-to-Male Jumper Wires**     | 20    | ₹3              | ₹60         | Breadboard-to-Arduino connections                    |
| 14      | **Male-to-Female Jumper Wires**   | 20    | ₹3              | ₹60         | Sensor, servo, and motor driver connections          |
| 15      | **Hookup Wire (Loose)**           | 8     | ₹5 (×2m)        | ₹10         | Power rail & chassis extensions                      |
                                                                     
## Mechanical Mounts & Assembly Consumables                    
                                                                      
| Sl. No. | Component / Tool                  | Qty   | Cost (INR)      | Notes                                               |
| :-----: | :-------------------------------: | :---: | :-------------: | :-------------------------------------------------: |
| 16      | **Ultrasonic Sensor Bracket**     | 2     | ₹80             | Mounts HC-SR04 sensors to the servo (`₹40 × 2`)     |
| 17      | **Hot Glue & Sticks**             | 1 set | ₹315            | Hot Glue Gun + Glue Stick (`₹200 + ₹115`)           |
| 18      | **Double-Sided Tape**             | 1     | ₹20             | Secures breadboard, buck converter, and UNO         |
| 19      | **Electrical Insulation Tape**    | 1     | ₹15             | Wire insulation & strain relief                     |
| 20      | **Paper Cutter**                  | 1     | ₹40             | Chassis & cable trimming                            |
| 21      | **Digital Multimeter**            | 1     | ₹200            | Continuity checks & LM2596 voltage calibration      |

---

## Cost Summary
* **Electronics, Power & Wiring Subtotal:** ₹2,738
* **Mounts, Tools & Assembly Consumables:** ₹670
* **Total Build Cost:** **₹3,408**
