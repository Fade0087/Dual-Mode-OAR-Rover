# Troubleshooting

Use this page to identify the next check. Change one thing at a time and compare the hardware with the current firmware pin map. Do not use old L298N wiring instructions for the current TB6612FNG firmware.

| Problem | Checks to make |
|---|---|
| Arduino IDE cannot upload the sketch | Confirm the USB cable supports data, select Arduino UNO, select the correct port, and close any program that may already be using the port. Recheck the exact error shown by the IDE. |
| Dashboard opens but shows no live data | The checked firmware sends telemetry through the HC-05 SoftwareSerial link on D11/D3, not through the UNO USB serial interface. Confirm the HC-05 is connected, the correct Bluetooth serial device is selected, the connection is set to 9600 baud, and the browser supports Web Serial. Direct USB telemetry is not implemented/verified in the checked sketch. |
| HC-05 does not communicate | Compare the connection with the firmware: Arduino D11 is SoftwareSerial RX and D3 is SoftwareSerial TX. The module's TXD goes to Arduino D11; Arduino D3 goes to module RXD. Confirm the exact module's voltage-level requirements. |
| Firmware uploads over USB but the dashboard has no USB telemetry | This is expected with the checked sketch: telemetry is sent through `btSerial` (HC-05 SoftwareSerial), not the UNO USB serial port. Use the supported HC-05 route or have the owner add and test a USB serial transport. |
| Bluetooth dashboard connection does not work | Check that the HC-05 is powered and paired, then check the virtual serial device and permissions for your operating system. Bluetooth setup is platform-dependent; do not apply broad permission changes without understanding them. |
| Servo does not move | Check the servo signal pin (left D9, right D10), mechanical mounting, and the approved servo power wiring. Disconnect power before changing connections. |
| Ultrasonic reading is stuck or unrealistic | Check the correct TRIG/ECHO pins, sensor orientation, secure connections, and whether the sensor has a clear path to the object. Test one sensor at a time using the project's approved procedure. |
| Rover moves in the wrong direction | Stop the test and compare motor grouping and polarity with the verified chassis wiring diagram. Do not randomly swap pins in the code. |
| One motor group does not respond | Check the TB6612FNG signal pins against the wiring reference and ask the owner to verify the driver's VM, VCC, STBY, and ground connections. |
| Rover behaves differently after a reboot | A valid EEPROM table loads in exploitation mode (`ε = 0`). A fresh or wiped table starts in exploration mode. Check the boot message and status LED behaviour. |
| Save or Wipe button behaves unexpectedly during USB use | The Save button uses D12. Wipe uses D1, which is also the UNO hardware UART TX pin. This is a known design caveat; confirm expected behaviour with the owner. |

## Before asking for help, collect this information

- Which version of the firmware are you using?
- Which motor-driver board is physically installed?
- Are you using USB or HC-05 for the dashboard connection?
- What exact symptom do you observe?
- What does the Arduino IDE or dashboard show?
- Which checks have already passed?

A photo of the complete wiring and a copy of the error message are more useful than a description such as “it is not working”. Hide any private device identifiers before sharing screenshots.
