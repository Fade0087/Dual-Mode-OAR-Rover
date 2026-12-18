# Start Here: Build and Run the OAR Rover

This guide is written for someone who is new to Arduino and robotics. It explains the order of work and links to the detailed references.

> **Build-status note:** the signal-pin assignments below have been checked against the current sketch. A complete, verified power schematic for the current TB6612FNG version is still required. **OWNER REVIEW REQUIRED — OR-01 and OR-02:** ask the project owner to confirm the battery, motor-driver, converter, and STBY connections before applying power. See `OWNER_REVIEW_NOTES.txt`.

## 1. Understand what you are building

The rover is a small four-wheel robot. It measures nearby objects with two ultrasonic sensors, moves the sensors using two servos, and uses an Arduino program to choose how to move.

The current version is the **autonomous Q-learning version**. Manual RC control is planned for v2.0 and is not part of the current v1.0 firmware.

## 2. Check the parts before assembly

Open [Parts and Tools](bom.md). Make sure you have the listed components and tools. Check the exact battery specifications and the motor-driver model with the project owner.

Do not substitute an L298N motor driver just because it appears in an older project note. The current firmware is written for a TB6612FNG driver.

## 3. Assemble the physical rover

Use the chassis kit's own assembly instructions for the chassis and motor mounting. The project documentation does not yet contain enough step-by-step photos to specify every screw, bracket, and mounting position.

A sensible assembly order is:

1. Assemble the 4WD chassis and fit its four motors and wheels.
2. Mount the Arduino and motor-driver board securely, keeping conductive parts from touching each other.
3. Mount the two servo motors and attach the ultrasonic-sensor brackets.
4. Mount one HC-SR04 sensor on each servo.
5. Secure the battery holder, buck converter, and wiring so that cables cannot touch the wheels or moving servos.
6. Add the LEDs and pushbuttons where they can be reached without touching moving parts.

Use the measured dimensions in [carDimensions.md](carDimensions.md) as reference measurements, not as a replacement for checking your actual chassis.

## 4. Confirm the wiring

Read [wiring.md](wiring.md) before connecting anything.

That page contains the signal-pin assignments used by the firmware. It also identifies the connections that still need confirmation from the owner, including the battery-pack specification and the exact power wiring for the TB6612FNG.

**Do not power the rover until the final power diagram has been checked.** In particular, do not guess the battery voltage, converter setting, or motor-driver supply connection.

## 5. Upload the firmware

1. Install and open the Arduino IDE.
2. Connect the Arduino UNO to the computer using a USB data cable.
3. Open this file:

   `firmware/v1_autonomous_oar/AI_OAR_4X4_16_STATE.ino`

4. In the IDE, select **Arduino UNO** as the board and choose the correct port.
5. Upload the sketch.
6. Confirm that the upload finishes successfully before moving on to the physical test.

The sketch uses the Arduino `Servo`, `EEPROM`, and `SoftwareSerial` libraries. These are included with the standard Arduino environment for the target board; no separate machine-learning package is needed.

## 6. Perform the first hardware check

Do the first check in a clear area with the wheels lifted clear of the surface and with an experienced person supervising the power setup.

- Check that the wiring is secure and that no cable can catch in a wheel or servo.
- Check that the servos move the sensors through their intended complementary sweep: left side `0°–90°`, right side `90°–180°`.
- Check that both sensors return changing distance readings when an object is moved in front of them.
- Check motor direction and stop behaviour using the project's approved test procedure.
- Stop and disconnect power if a component becomes unusually hot, makes an unexpected sound, or behaves unpredictably.

The repository does not yet provide recorded pass/fail results for every one of these checks. Use [TESTING.md](TESTING.md) to record the results rather than assuming they have passed.

## 7. Open the dashboard

1. Open `dashboard/index.html` in a browser that supports the Web Serial API. The repository currently identifies Chrome and Edge.
2. For live telemetry with the checked firmware, pair/connect the HC-05 and select its serial device in the dashboard.
3. Set the connection to **9600 baud**.
4. Check whether the dashboard receives telemetry.

**OWNER REVIEW REQUIRED — OR-06:** the checked sketch sends telemetry through `SoftwareSerial` on D11/D3 (`btSerial`). It does not send telemetry through the UNO USB `Serial` interface. The USB cable is used to upload the sketch; direct USB dashboard streaming must not be advertised until firmware support is added and tested. The owner should confirm the intended browser and operating-system steps for connecting the paired HC-05 serial port.

The firmware sends a data line containing the left and right distances, current state, selected action, reward, exploration value, and four Q-values.

### Try the simulator without the rover

Open the same dashboard and choose **Run Simulator**. The 2D raycast simulator runs in the browser and does not require the physical hardware. It is a software simulation, not a test of the real motors or sensors.

## 8. Understand the first boot and saved learning

- If no valid saved Q-table is found, the firmware starts a fresh learning session with exploration enabled.
- Pressing the Save button on D12 stores the current Q-table in the Arduino's EEPROM.
- On a later boot, if the saved table passes the firmware's validity checks, the rover enters exploitation mode (`ε = 0`) and chooses actions using the saved table.
- The Wipe button on D1 clears the saved table and restarts learning from the initial values.
- The firmware also accepts `S` to save and `W` to wipe over the HC-05 serial link.

**OWNER REVIEW REQUIRED — OR-05:** D1 is also the Arduino UNO hardware UART TX pin. This shared use may interact with USB serial activity. The owner must confirm the physical button wiring and expected behaviour during upload/debugging before this is treated as a beginner-ready instruction.

## 9. If something does not work

Use [Troubleshooting](TROUBLESHOOTING.md). Do not randomly move wires or change firmware pin numbers. First compare the physical connections with the current sketch and the verified wiring diagram.

## 10. Record what you tested

Use [TESTING.md](TESTING.md) to record the date, hardware version, test setup, result, and any issue found. A project becomes much more useful to future builders when its performance claims are backed by repeatable test evidence.
