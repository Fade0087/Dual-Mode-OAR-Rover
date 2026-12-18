# Car and Sensor Hardware Specifications

Recorded in the repository on 2026-12-07. Values are the team's recorded measurements; re-check them if the chassis or sensor mounts change.

## Raw measurements

### Chassis and wheel geometry

| Measurement | Recorded value |
|---|---:|
| Car length | 27 cm |
| Car width (outside of wheels) | 16 cm |
| Maximum chassis height | 4.65 cm |
| Table to lower deck | 2 cm |
| Lower deck to upper deck | 2.8 cm |
| Rear wheel centre-to-centre distance (track) | 15.5 cm |
| Rear wheel centre to front wheel centre (wheelbase) | 11.1 cm |

### Servo and ultrasonic sensor placement

| Measurement | Recorded value |
|---|---:|
| Distance between servo inside edges | 5.5 cm |
| Distance between servo outside edges | 7.9 cm |
| HC-SR04 echo centre to trigger centre on one sensor | 2.8 cm |
| Left echo centre to right echo centre | 6.7 cm |
| Right trigger centre to left trigger centre | 6.7 cm |
| Right echo to left trigger | 4.2 cm |
| Right trigger to left echo | 9.3 cm |
| Left upper-deck edge to left echo | 4 cm |
| Right upper-deck edge to right echo | 3.3 cm |
| Sensor echo/trigger level above upper deck | 8.7 cm |

## Derived geometry (from recorded measurements)

- Chassis diagonal: `sqrt(27² + 16²) = 31.38 cm`; half-diagonal is approximately `15.69 cm`. This is a geometric estimate and does not include an additional safety margin for mounted parts.
- Inferred upper-deck width: `4.0 + 6.7 + 3.3 = 14.0 cm`.
- Sensor height above the flat surface: `4.65 + 8.7 = 13.35 cm` using the recorded maximum chassis height. Using the stacked deck measurements gives about `13.50 cm`; the difference should be resolved by re-measuring if it matters to calibration.

These dimensions help explain the project's calibration choices. They do not, by themselves, prove that the distance thresholds are safe for every speed, surface, or battery condition.
