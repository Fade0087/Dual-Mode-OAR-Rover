# Test Plan and Results Log

This page separates **features implemented in code** from **behaviour verified on the physical rover**. A feature should not be described as fully tested until a repeatable test has been performed and its result recorded.

## Test record template

Copy this table for each test session.

| Field | Record |
|---|---|
| Date and time | Not recorded yet |
| Firmware revision / commit | Not recorded yet |
| Physical motor-driver board | Confirm exact board |
| Battery pack specification | Confirm exact pack |
| Test surface | Record surface and condition |
| Test area | Record dimensions and obstacle layout |
| Number of trials | Record count |
| Result | Pass / Fail / Needs investigation |
| Notes / evidence | Add photo, video, serial log, or issue link |

> **OWNER REVIEW / TEST EVIDENCE REQUIRED — OR-03, OR-08 and OR-09:** all rows below are test proposals until someone performs them and records the result. Do not change “Not recorded” to “Pass” without dated evidence. See `OWNER_REVIEW_NOTES.txt`.

## Recommended verification checklist

| Test | What to observe | Result |
|---|---|---|
| Firmware upload | Arduino IDE reports a successful upload to the UNO. | Not recorded |
| Servo sweep | Left and right sensors move through their intended complementary sweep without catching on the chassis. | Not recorded |
| Left ultrasonic sensor | Distances change plausibly as an object is moved in front of the sensor. | Not recorded |
| Right ultrasonic sensor | Distances change plausibly as an object is moved in front of the sensor. | Not recorded |
| Motor direction | Confirm the four-wheel motor grouping and verify forward, reverse, left pivot, and right pivot on the assembled rover. | Not recorded |
| Motor stop behaviour | Confirm whether the actual behaviour is coast, short brake, or another mode using the exact driver board and a controlled physical test. | Not recorded |
| Fresh learning boot | Firmware reports that no valid saved Q-table was found and starts with exploration enabled. | Not recorded |
| Q-table save | Save action produces the expected confirmation and a valid table is present after reboot. | Not recorded |
| Q-table load | A valid saved table is loaded and the firmware enters exploitation mode. | Not recorded |
| Q-table wipe | Wipe resets the Q-table and restarts learning. | Not recorded |
| HC-05 serial telemetry | A correctly formatted telemetry line is received over the HC-05 SoftwareSerial link at 9600 baud. | Not recorded |
| Direct USB dashboard telemetry | Verify whether any current firmware revision supports telemetry over the UNO onboard USB serial path. The checked sketch does not. | Not implemented / not verified |
| Dashboard live view | The dashboard displays live values from the rover. | Not recorded |
| Dashboard simulator | The 2D simulator runs without physical hardware. | Not recorded |

## Performance measurements to add

For an expert-quality project report, collect repeatable measurements rather than using unsupported claims such as “highly accurate” or “works perfectly”. Useful measurements include:

- Number of successful obstacle-avoidance trials out of total trials.
- Number and type of collisions or near-collisions observed during controlled tests.
- Average time to complete a defined test course.
- Number of Q-learning updates or duration of each training session.
- Behaviour before and after saving/reloading a Q-table.
- Sensor reading error compared with a measured reference distance.
- Runtime and power behaviour under the same test conditions.

Record the course, obstacle placement, surface, battery condition, number of runs, and firmware revision for every result. Do not compare results from different setups as though they were the same experiment.
