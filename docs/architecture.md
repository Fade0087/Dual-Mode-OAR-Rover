# Under the Hood: State Math & Telemetry Format

## 1. Perception & Spatial Memory
Both ultrasonic sensors sweep `180°` in `10°` steps (`sStepDeg`). Because two HC-SR04 sensors pinging at the same time will pick up each other's echoes, the sensor state machine enforces a `40 ms` gap (`u1U2Gap`) between triggering the left sensor and the right sensor.

1. **Three Sectors with `600 ms` Expiry:** Each `180°` sweep is split into three zones: `< 60°`, `60°–120°`, and `> 120°`. As the servo sweeps, it timestamps each sector reading (`leftSectorTime` / `rightSectorTime`) and takes the minimum distance across all non-expired sectors (`sectorExpiryMs = 600 ms`). Stale obstacle readings older than `600 ms` are discarded so phantom obstacles do not linger after the robot turns away.
2. **Distance Bands:** Raw centimeter values are grouped into four bands:
   - **Band 0 (`Far`):** `> 160 cm`
   - **Band 1 (`Medium`):** `101 – 160 cm`
   - **Band 2 (`Close`):** `61 – 100 cm`
   - **Band 3 (`Critical`):** `≤ 60 cm`
3. **Fast Hysteresis (`250 ms`):** Escalations to a closer danger band update immediately. De-escalations stay locked for `250 ms` (`hysteresisHold`—kept strictly below the `350 ms` action tick so valid clearance transitions register within a single decision cycle).

## 2. Q-Learning Setup

### States ($0 \dots 15$) & Optimistic Initialization
Combining 4 bands on the left with 4 bands on the right gives 16 discrete states:
$$S = 4 \times B_{\text{left}} + B_{\text{right}}$$
All Q-table entries initialize to `5.0` (`qOptimisticInit`) instead of `0.0` so rarely visited states actively try unexplored actions rather than locking onto the first neutral move.

### Actions ($0 \dots 3$)
Each chosen action runs for `350 ms` (`actionDur`) before the agent evaluates the new state:
- **Action `0` (`actForward`):** Left `+150` PWM, Right `+150` PWM
- **Action `1` (`actPivotRight`):** Left `+100` PWM, Right `-100` PWM
- **Action `2` (`actPivotLeft`):** Left `-100` PWM, Right `+100` PWM
- **Action `3` (`actReverse`):** Left `-150` PWM, Right `-150` PWM

### Context-Aware Reward Shaping
- **Forward (`actForward`):** `-100.0` if both sides enter `Critical`; `-55.0` if either side enters `Close`/`Critical`; `+14.0` when both sides were `Far`; `+4.0` in `Medium` corridors.
- **Pivots (`actPivotRight` / `actPivotLeft`):** Rewards pivoting away from the more threatened side—`+55.0` if a `Close`/`Critical` obstacle drops down a band, `+24.0` to `+34.0` proportional to centimeter clearance gained, `+16.0` to `+18.0` for clearing symmetric/medium obstacles, `-6.0` for spinning in wide-open space, and `-35.0` for turning into the blocked side.
- **Reverse (`actReverse`):** `+50.0` (or `+35.0`) when escaping bilateral `Critical` traps; `+20.0` to `+35.0` when both sides are `Close`/`Critical`; `-15.0` for reversing in wide-open space.

### Bellman & Symmetric Mirror Updates
At the end of every `350 ms` step, the agent updates the experienced state-action pair ($\alpha = 0.2, \gamma = 0.8$):
$$Q(S, A) \leftarrow Q(S, A) + \alpha \Big[ R + \gamma \max_{a'} Q(S', a') - Q(S, A) \Big]$$
To double sample efficiency on a symmetric chassis, it also applies a half-rate (`0.5 × α`) update to the left-right mirrored state-action pair. Exploration decays per state based on visit count:
$$\epsilon(S) = \max\left(0.05,\ \frac{1}{\sqrt{1 + 0.25 \cdot N(S)}}\right)$$

## 3. Bluetooth Serial Telemetry & Remote Commands (`9600` Baud)
Hardware UART (`D0`/`D1`) is intentionally disabled so `D1` functions as the physical Wipe button. All telemetry and remote commands run over `SoftwareSerial` (`RX = D6`, `TX = D5`) at `9600` baud:

- **Outgoing Telemetry Frame (every `350 ms`):**
  ```text
  TELEMETRY,<distLeftCm>,<distRightCm>,<state>,<action>,<reward>,<epsilon>,<Q0>,<Q1>,<Q2>,<Q3>
  ```
- **Incoming Remote Commands:** Sending `'S'` or `'s'` saves the Q-table to EEPROM; sending `'W'` or `'w'` wipes EEPROM and resets learning.
