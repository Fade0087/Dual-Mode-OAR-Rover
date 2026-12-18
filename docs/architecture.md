# Technical Architecture — How the Rover Makes Decisions

This page explains the current autonomous firmware in two layers: first in plain language, then with the engineering details.

## 1. System overview in plain language

The firmware repeats a simple cycle:

1. **Look:** the two ultrasonic sensors measure the distance on the left and right.
2. **Describe the situation:** each side is placed into one of four distance groups: Far, Medium, Close, or Critical.
3. **Choose a movement:** the Q-learning agent selects forward, pivot right, pivot left, or reverse.
4. **Move:** the motors perform the chosen action for about 350 ms.
5. **Check the result:** the firmware reads the new situation and calculates a reward.
6. **Update memory:** the Q-table is updated so the agent can use the experience in later decisions.

This is tabular Q-learning. The current system does not use a neural network.

## 2. Sensor scanning and filtering

- The left servo scans from `0°` to `90°`.
- The right servo scans from `90°` to `180°`.
- The step size is `15°`.
- The firmware allows `55 ms` for a servo to settle before taking the next reading.
- The firmware waits `40 ms` between the left and right ultrasonic measurements to reduce cross-talk.
- Each side stores recent readings in three directional sectors. A reading expires after `950 ms`.
- When the rover chooses a pivot or reverse action, the sector cache is cleared so old readings do not incorrectly describe the new direction.

### Distance bands

The current firmware uses the following cut-offs:

| Band number | Name | Distance |
|---:|---|---:|
| 0 | Far | Greater than 115 cm |
| 1 | Medium | 76–115 cm |
| 2 | Close | 41–75 cm |
| 3 | Critical | 40 cm or less |

The firmware applies hysteresis: a more dangerous band is accepted immediately, while a less dangerous band must remain stable for `150 ms` before the filtered state is relaxed. This reduces rapid switching when readings move around a boundary.

## 3. The 16 states

Each side has four possible distance bands. Combining the left and right bands creates `4 × 4 = 16` possible states.

The firmware encodes a state as:

\[
S = 4B_{left} + B_{right}
\]

where each band value is 0, 1, 2, or 3.

For example, if the left side is Close (`2`) and the right side is Far (`0`), the state number is `4 × 2 + 0 = 8`.

## 4. The four actions

| Action number | Name | Left motor command | Right motor command | Meaning |
|---:|---|---:|---:|---|
| 0 | Forward | +125 PWM | +125 PWM | Move forward |
| 1 | Pivot right | +150 PWM | −150 PWM | Turn right in place |
| 2 | Pivot left | −150 PWM | +150 PWM | Turn left in place |
| 3 | Reverse | −125 PWM | −125 PWM | Move backward |

Each action is run for `350 ms` before the next state and reward are evaluated. PWM commands are in the Arduino range from 0 to 255; the sign in the table indicates the firmware direction command. **OWNER REVIEW REQUIRED — OR-03:** confirm that the physical motor grouping and polarity make these commands move the rover in the directions named in the table.

## 5. How Q-learning works here

The Q-table stores a score for every state/action combination. There are `16 × 4 = 64` values.

- A larger Q-value means the firmware currently considers that action more useful in that state.
- A reward tells the agent whether the outcome was useful according to the project's reward rules.
- The firmware updates the chosen state/action entry using the Bellman Q-learning update:

\[
Q(S,A) \leftarrow Q(S,A) + \alpha\left[R + \gamma\max_{a'}Q(S',a') - Q(S,A)\right]
\]

Current parameters:

| Parameter | Value | Plain-language meaning |
|---|---:|---|
| Learning rate, `α` | 0.2 | How strongly a new result changes an existing Q-value |
| Discount factor, `γ` | 0.8 | How much the next state's best value matters |
| Initial Q-value | 5.0 | Gives unexplored actions an optimistic starting score |
| Initial exploration, `ε` | 1.0 | A fresh session begins by exploring |
| Minimum exploration, `ε` | 0.05 | Exploration does not fall below 5% during a fresh session |
| Action duration | 350 ms | How long each selected movement runs before evaluation |

Exploration is calculated separately for each state using its visit count:

\[
\epsilon(S)=\max\left(0.05,\frac{1}{\sqrt{1+0.25N(S)}}\right)
\]

The firmware also applies a half-rate mirrored update (`0.5 × α`) to the corresponding left-right mirrored state/action pair. A right pivot maps to a left pivot in the mirrored action.

## 6. Reward design

The reward rules are designed to encourage safer clearance and discourage moves that increase proximity risk.

| Action | Current reward behaviour (summary) |
|---|---|
| Forward | `−100` if both sides become Critical; `−55` if either side becomes Close or Critical; `+14` when the previous state had both sides Far; otherwise `+10`. |
| Pivot | Rewards turning away from the more threatened side; can give `+55` when the threatened side improves by one band; rewards open-space spinning with `−6`; turning into the blocked side receives `−35`. |
| Reverse | Rewards escaping dual-Critical or dual-Close situations; reversing in open space receives `−15`. |

The full reward logic is implemented in `getReward()` and `computePivotReward()` in the firmware. The table above is a readable summary, not a substitute for those functions.

## 7. Saving and loading learning

- The Q-table contains 64 floating-point values. On the target Arduino UNO, the firmware stores 256 bytes of Q-values plus a 4-byte marker (`AIOR`) in EEPROM.
- The Save button is assigned to D12. The serial command `S` also saves the table.
- The Wipe button is assigned to D1. The serial command `W` clears the saved table and resets the learning state.
- On boot, the firmware checks the marker and validates the stored Q-values.
- If a valid table is loaded, the firmware sets `ε = 0` and enters exploitation mode.
- If no valid table is found, the firmware starts a fresh learning session.

Because the valid-table boot path sets exploration to zero, the current implementation uses the saved policy rather than continuing to explore after loading it.

## 8. Serial telemetry

The firmware sends one comma-separated telemetry line after each learning update, at 9600 baud, through the HC-05 SoftwareSerial object on Arduino D11/D3:

```text
TELEMETRY,<distLeftCm>,<distRightCm>,<state>,<action>,<reward>,<epsilon>,<Q0>,<Q1>,<Q2>,<Q3>
```

| Field | Meaning |
|---|---|
| `distLeftCm` | Latest filtered left-side distance in centimetres |
| `distRightCm` | Latest filtered right-side distance in centimetres |
| `state` | Current state number from 0 to 15 |
| `action` | Selected action number from 0 to 3 |
| `reward` | Reward calculated after the action |
| `epsilon` | Current exploration value |
| `Q0`–`Q3` | Q-values for the four actions in the current state |

**OWNER REVIEW REQUIRED — OR-06:** the serial commands currently handled by the firmware are `S`/`s` for save and `W`/`w` for wipe. The checked sketch uses the HC-05 `SoftwareSerial` path on D11/D3; it does not use the Arduino UNO USB `Serial` interface for telemetry. The owner should confirm the supported browser/operating-system connection procedure. Direct USB dashboard streaming is not implemented in the checked sketch.

## 9. Firmware structure

The main loop calls separate update functions for the sensor state machine, buttons, serial commands, LEDs, and learning agent. The main `loop()` does not call `delay()`. Short timing operations exist in helper/setup code, so the project should be described as using a non-blocking main-loop design rather than claiming that every function is completely non-blocking.

## 10. Hardware implementation note — OWNER REVIEW REQUIRED (OR-08)

The firmware comment describes the TB6612FNG zero-speed motor state as short braking. However, the `driveMotor()` implementation sets both direction inputs HIGH and writes PWM 0. The actual electrical behaviour should be checked against the exact TB6612FNG module and its truth table, then tested on the assembled rover, before the documentation claims a specific braking mode. Do not rely on a source-code comment alone for that claim.

## 11. Current and planned scope

- **Current:** autonomous Q-learning, sensor scanning, EEPROM save/load, serial telemetry, dashboard, and browser simulator.
- **Planned:** Bluetooth mode selection between autonomous and manual RC, manual drive commands (`F`, `B`, `L`, `R`, `S`), and a dashboard control pad.

The manual RC feature should remain labelled as planned until its firmware, wiring, and dashboard controls are implemented and tested.
