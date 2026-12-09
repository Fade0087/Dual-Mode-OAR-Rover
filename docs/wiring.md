# AI OAR — Pins & Connections

## Pins

### Digital Pins
1. **HC-05 TX:** `5`
2. **HC-05 RX:** `6`
3. **LEFT MOTOR SPEED:** `3`
4. **LEFT MOTOR INPUT1:** `2`
5. **LEFT MOTOR INPUT2:** `4`
6. **RIGHT MOTOR SPEED:** `11`
7. **RIGHT MOTOR INPUT1:** `7`
8. **RIGHT MOTOR INPUT2:** `8`
9. **SERVO LEFT:** `9`
10. **SERVO RIGHT:** `10`
11. **SAVE BUTTON:** `12`
12. **WIPE BUTTON:** `1`
13. **LED YELLOW:** `13`

### Analog Pins
1. **US1(HC-SR04) TRIG:** `A0`
2. **US1(HC-SR04) ECHO:** `A1`
3. **US2(HC-SR04) TRIG:** `A2`
4. **US2(HC-SR04) ECHO:** `A3`
5. **LED GREEN:** `A4`
6. **LED RED:** `A5`

## Connections

1. **BATTERY 12V (-VE) TO:**
   1. L298N (GND)
   2. LM2596 (Vin-)
2. **BATTERY 12V (+VE) TO:**
   1. L298N (12V)
   2. LM2596 (Vin+)
   > **Note:** Regulate LM2596 to output 5V.
3. **LM2596 (VOUT+) TO:** BREADBOARD(1 rail to make it the +ve rail)
4. **BREADBOARD (+ve rail) TO:**
   1. HC-SR04 (Vcc) (Left)
   2. HC-SR04 (Vcc) (Right)
   3. SG-90 (Vcc) (Right)
   4. SG-90 (Vcc) (Left)
   5. HC-05 (Vcc)
   6. ARDUINO(VCC)
   > **Note:** Connect one of the pins from 1 row to another row of the breadboard if you run out of pins to use on that row.
5. **ARDUINO (GND)** to BREADBOARD (2nd rail say -ve rail)
6. **BREADBOARD (-ve rail) TO:** 
   1. HC-SR04 (GND) (Left)
   2. HC-SR04 (GND) (Right)
   3. SG-90 (GND) (Left)
   4. SG-90 (GND) (Right)
   5. HC-05 (GND)
   6. 220 Ω resistor (any terminal)
   7. 220 Ω resistor (any terminal)
   8. 220 Ω resistor (any terminal)
   9. Save PushButton (any of the 4 legs)
   10. Wipe PushButton (any of the 4 legs)
   11. LM2596 (VOUT -)
   12. L298N (GND)
   > **Note:** Connect one of the pins from 1 row to another row of the breadboard if you run out of pins to use on that row.
7. **ARDUINO (pin D1)** to Wipe Pushbutton (diagonally from the GND connected leg of the button)
8. **ARDUINO (pin D2)** to L298N (IN1) (For Left Motor direction 1)
9. **ARDUINO (pin D3)** to L298N (EnableA/ENA) (For Left Motor Speed Control)
10. **ARDUINO (pin D4)** to L298N (IN2) (For Left Motor direction 2)
11. **ARDUINO (pin D5)** to HC-05 (tx)
12. **ARDUINO (pin D6)** to HC-05 (rx)
13. **ARDUINO (pin D7)** to L298N (IN3) (Right Motor Direction 1)
14. **ARDUINO (pin D8)** to L298N (IN4) (Right Motor Direction 2)
15. **ARDUINO (pin D9)** to SG-90 (Signal (Yellow wire)) (Left)
16. **ARDUINO (pin D10)** to SG-90 (Signal (Yellow wire)) (Right)
17. **ARDUINO (pin D11)** to L298N (EnableB/ENB) (For Right Motor Speed Control)
18. **ARDUINO (pin D12)** to Save PushButton
19. **ARDUINO (pin D13)** to Yellow LED (Anode (Larger leg (if not cut)))
20. **ARDUINO (pin A0)** to Left HC-SR04 (Trig)
21. **ARDUINO (pin A1)** to Left HC-SR04 (Echo)
22. **ARDUINO (pin A2)** to Right HC-SR04 (Trig)
23. **ARDUINO (pin A3)** to Right HC-SR04 (Echo)
24. **ARDUINO (pin A4)** to Green LED (Anode (Larger leg (if not cut)))
25. **ARDUINO (pin A5)** to Red LED (Anode (Larger leg (if not cut)))
