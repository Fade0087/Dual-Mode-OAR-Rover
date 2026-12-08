# Car & Sensor Hardware Specifications

**Recorded:** 2026-12-07

## Raw Measurements

### Chassis & Wheel Geometry
- **Car length:** `27 cm`
- **Car width (exterior of wheels):** `16 cm`
- **Max height of the car (chassis):** `4.65 cm`
- **Height from ground (flat tabletop) to lower deck (outside, towards ground):** `2 cm`
- **Height between lower deck (outside, towards ground) and upper deck (outside, towards top):** `2.8 cm`
- **Distance between left rear wheel (centre) and right rear wheel (centre):** `15.5 cm`
- **Length between rear wheel (centre) and front wheel (centre) (wheelbase):** `11.1 cm`

### Servo & Ultrasonic Sensor (HC-SR04) Placement
- **Distance between left and right servos (inside edge to inside edge):** `5.5 cm`
- **Distance between left and right servos (outside edge to outside edge):** `7.9 cm`
- **Distance between echo mesh (centre) and trig mesh (centre) on one HC-SR04:** `2.8 cm`
- **Left echo (centre of mesh) to right echo (centre of mesh):** `6.7 cm`
- **Right trigger (centre) to left trigger (centre):** `6.7 cm`
- **Right echo to left trigger:** `4.2 cm`
- **Right trigger to left echo:** `9.3 cm`
- **Left edge of car (upper deck) to left echo (X-axis only):** `4 cm`
- **Right edge of car (upper deck) to right echo (X-axis only):** `3.3 cm`
- **Distance between echo & triggers of both left and right sensors to upper deck (Z-axis):** `8.7 cm`

---

## Derived Geometry (Calculated from Raw Measurements)
- **Chassis diagonal / swept spin radius (center-pivot):** `sqrt(27^2 + 16^2) = 31.38 cm` diameter (`~15.69 cm` radius from center; add overhang/sensor allowance for safe clearance).
- **Inferred upper deck width (X-axis):** `4.0 + 6.7 + 3.3 = 14.0 cm` (wheels protrude `~1.0 cm` past each side of the upper deck to reach `16 cm` exterior width).
- **Left/right sensor X-offset asymmetry:** Left echo is `4.0 cm` from left deck edge vs. right echo `3.3 cm` from right deck edge (`0.7 cm` shift right); both modules share the same `Echo -> Trig` orientation (`+2.8 cm` rightward), placing the inboard `Trig_L` ~`4.2 cm` from `Echo_R` and outboard `Trig_R` near the right deck edge.
- **Servo body width & center spacing:** `(7.9 - 5.5) / 2 = 1.2 cm` body width; `5.5 + 1.2 = 6.7 cm` center-to-center (matching `6.7 cm` echo-to-echo and trig-to-trig).
- **Sensor height above flat tabletop:** `4.65 + 8.7 = 13.35 cm` (using measured max chassis height; `2.0 + 2.8 + 8.7 = 13.50 cm` using stacked deck measurements).
