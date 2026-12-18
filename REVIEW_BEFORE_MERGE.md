# Review Before Merge — Maintainer Checklist

This file is the short owner checklist for the documentation branch. The detailed questions, affected file sections, and evidence needed to close each item are in [`OWNER_REVIEW_NOTES.txt`](OWNER_REVIEW_NOTES.txt).

**Important:** the documentation branch intentionally labels unresolved facts. A label is not a claim that the hardware is faulty; it means the repository evidence is not enough to publish that detail as confirmed.

## Source-derived details already reflected in the guide

The documentation records the current firmware signal assignments, sensor sweep values, distance bands, learning parameters, EEPROM layout, and serial data format. These values should be checked again if the firmware changes.

## Owner decisions / confirmations needed

| ID | Topic | Where the label appears | What the owner should provide |
|---|---|---|---|
| OR-01 | Battery and full power path | `docs/wiring.md` §5; `docs/START_HERE.md` §4; `docs/bom.md` | Final as-built power diagram, battery specification, measured converter output, and ground arrangement. |
| OR-02 | TB6612FNG board and STBY | `docs/wiring.md` §§1, 5; `docs/bom.md` | Exact board/module version, pin labels, STBY connection, and supply-pin arrangement. |
| OR-03 | Physical motor grouping and direction | `docs/wiring.md` §1; `docs/architecture.md` §4; `docs/TESTING.md` | Labelled motor-to-driver mapping and recorded direction test. |
| OR-04 | HC-05 input voltage | `docs/wiring.md` §3; `docs/bom.md` | Exact module/breakout version and confirmation of its RXD input-level requirements / level conversion. |
| OR-05 | D1 Wipe button and UART TX sharing | `docs/wiring.md` §4; `docs/START_HERE.md` §8 | Physical button diagram and confirmed behaviour during USB upload/debugging. |
| OR-06 | Bluetooth versus USB dashboard transport | `docs/START_HERE.md` §7; `README.md`; `docs/architecture.md` §8 | Confirm the supported browser/OS connection procedure for HC-05 and whether USB telemetry is intentionally unsupported or should be implemented. |
| OR-07 | BOM quantities and costs | `docs/bom.md` | Correct part counts, exact variants, purchase sources, and dated prices; confirm whether ₹3,408 is retained only as historical. |
| OR-08 | Motor stop / braking behaviour | `docs/architecture.md` §10; `docs/TESTING.md` | Confirm the exact driver truth-table state and record the observed physical behaviour. |
| OR-09 | Physical test evidence | `docs/TESTING.md` | Dated results with firmware revision, hardware version, test surface, obstacle setup, trial count, and evidence. |

## Suggested review order

1. Resolve OR-01 and OR-02 before describing the hardware guide as safe to build from.
2. Resolve OR-03, OR-04, and OR-05 before presenting the complete wiring as final.
3. Resolve OR-06 before claiming direct USB dashboard telemetry or publishing a definitive connection tutorial.
4. Resolve OR-07 and add physical build photographs / circuit diagrams.
5. Resolve OR-08 and OR-09 with tests on the actual assembled rover.
6. Confirm that manual RC remains labelled **planned** until the feature is implemented and tested.

## Merge guidance

The documentation improvement can be reviewed as a separate branch. However, the repository should not be described as fully beginner-buildable until the power diagram and the other critical hardware questions are answered. The owner may choose to merge the documentation with the visible review labels left in place, then resolve the remaining items in follow-up commits.
