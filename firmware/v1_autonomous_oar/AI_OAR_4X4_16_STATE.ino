#include <Servo.h>
#include <EEPROM.h>
#include <SoftwareSerial.h>
#include <math.h>

#define tx 3    
#define rx 11 
// TB6612FNG Dual MOSFET Motor Driver (wire TB6612FNG STBY pin -> 5V VCC)
#define mls 5   // Left motor PWMA (Timer0)
#define mld1 2  // Left motor AIN1
#define mld2 4  // Left motor AIN2
#define mrs 6   // Right motor PWMB (Timer0)
#define mrd1 7  // Right motor BIN1
#define mrd2 8  // Right motor BIN2
// Calibrated for TB6612FNG MOSFET (~0.5V drop vs ~2.5V on BJT L298N)
#define ds 125  // Cruise drive speed (controlled travel per 350ms tick)
#define ts 150  // Pivot turning speed (overcomes 4WD skid-steer scrub without spinout)
#define sl 9  //servo left 
#define sr 10  //servo right
#define sMinDeg 0   // left servo outward limit (right = 90 + servoAngle)
#define sMaxDeg 90  // left forward center limit (right = 180 outward)
#define sStepDeg 15 // 6 steps across 0..90 deg (L) & 90..180 deg (R)
#define servoSettleMs 55 // ms for servo to physically reach 15 deg step before pinging
#define u1Trig A0
#define u1Echo A1
#define u2Trig A2
#define u2Echo A3
#define trigWid 10 //trigger width
#define echoTimeout 25000UL  
#define u1U2Gap 40 // Gets a time gap bw u1 u2 scan
#define maxDist 400 // value for nothing is detected
#define saveButton 12
#define wipeButton 1 // WARNING: D1 is Hardware UART TX; avoid pressing while USB-Serial is active
#define ledRed A5   // Critical 
#define ledYellow 13  // Danger
#define ledGreen A4 // Clear

// Physical Car & Sensor Geometry (from car_dimensions.md)
#define CAR_LENGTH_CM       27.0f
#define CAR_WIDTH_CM        16.0f
#define CAR_WHEELBASE_CM    11.1f
#define CAR_TRACK_CM        15.5f
#define CAR_SPIN_RADIUS_CM  15.69f // sqrt(27^2 + 16^2) / 2 center-pivot swept radius
#define SENSOR_RECESS_CM    3.5f   // sensor sits 3.5cm behind front bumper (Z=10cm vs 13.5cm)
#define SENSOR_HEIGHT_CM    13.35f // 4.65cm chassis + 8.7cm mast above floor

#define nState 16 // 4 x 4 bands
#define nAction 4
#define alpha 0.2f //learn rate
#define gamma  0.8f  // Discount factor
#define epStart 1.0f // Pure exploration at first boot
#define epMin 0.05f
#define qOptimisticInit 5.0f // Optimistic start so rare states explore untried actions
#define actionDur 350 // How long each action runs before update
#define debounce 50
#define blinkInterval 100 // ms per flash state
#define eepromAddr 0
#define eepromMagic 0x41494F52UL // "AIOR" magic header to prevent false EEPROM loads
#define qValidLimit 1000.0f  //Q beyond this is treated as corrupt
#define serialBaud  9600
// Distance band thresholds (derived from 15.69cm spin radius + 3.5cm recess + 350ms stopping margin)
#define bandFar 115
#define bandMedium 75
#define bandClose 40
#define hysteresisHold 150 
#define sectorExpiryMs 950 // > ~930ms one-way sweep so forward zone stays valid; cleared on pivot/rev
#define nSectors 3

// ENUMS
enum Action { actForward = 0, 
              actPivotRight = 1,
              actPivotLeft = 2, 
              actReverse = 3 };

// Sensor/servo states
enum SensorStage {stSettle,
                  stTrigL, 
                  stEchoL, 
                  stGapL,
                  stTrigR, 
                  stEchoR, 
                  stGapR };

// GLOBALS
SoftwareSerial btSerial(rx, tx);
Servo servoLeft;
Servo servoRight;

float qTable[nState][nAction];
uint16_t stateVisits[nState];
float epsilon = epStart;
bool  exploitMode = false;  // true when a valid table was loaded

// Latest distances (cm);
volatile int distLeftCm  = maxDist;
volatile int distRightCm = maxDist;
int leftSectors[nSectors]  = {maxDist, maxDist, maxDist};
int rightSectors[nSectors] = {maxDist, maxDist, maxDist};
unsigned long leftSectorTime[nSectors]  = {0, 0, 0};
unsigned long rightSectorTime[nSectors] = {0, 0, 0};
int filteredLeftBand = 0;
int filteredRightBand = 0;
unsigned long leftDangerTime = 0;
unsigned long rightDangerTime = 0;

// Sensor machine bookkeeping
SensorStage sensorStage = stTrigL;
unsigned long trigTimeUs = 0;
unsigned long echoStartUs = 0;
bool echoSeen = false;
unsigned long gapStartMs = 0;

// Servo sweep bookkeeping
int servoAngle = sMinDeg;
int servoDir   = 1;

// Learning agent bookkeeping
bool actionActive = false;
int currentState = 0;
int currentAction = actForward;
int prevDistLeftCm = maxDist;
int prevDistRightCm = maxDist;
unsigned long actionStartMs = 0;

// Button debounce bookkeeping (dedicated SAVE and WIPE switches)
int lastRawSave = HIGH;
int stableSave = HIGH;
unsigned long lastSaveChange = 0;

int lastRawWipe = HIGH;
int stableWipe = HIGH;
unsigned long lastWipeChange = 0;

// Non-blocking blinker state
int blinkTargetPin = -1;
int blinkFlashesLeft = 0;
unsigned long lastBlinkTime = 0;
bool currentBlinkState = false;

// FUNCTION PROTOTYPES 
void  driveMotor(uint8_t en, uint8_t inA, uint8_t inB, int speed);
void  setMotors(int leftSpeed, int rightSpeed);
void  executeAction(int action);
void  advanceServos();
void  startTrigger(uint8_t trigPin);
bool  pollEcho(uint8_t echoPin, int &distOut);
void  updateSensors();
int   sectorMinDist(const int sectors[], const unsigned long times[], int latestDist);
void  initQTable(float initialVal);
int   getSector(int angle);
int   getBand(int dist);
int   readState();
float computePivotReward(int prevPrimaryBand, int prevSecondaryBand, int nextPrimaryBand, int prevPrimaryCm, int currPrimaryCm);
float getReward(int prevState, int newState, int action, int prevDistL, int prevDistR, int currDistL, int currDistR);
float getStateEpsilon(int state);
int   mirrorState(int state);
int   mirrorAction(int action);
float maxQ(int state);
int   bestAction(int state);
int   chooseAction(int state);
void  beginAction();
void  updateAgent();
void  saveQTable();
bool  loadQTable();
void  wipeQTable();
void  updateButtons();
void  updateLEDs();
void  updateSerialCommands();
void  emitTelemetry(float reward);

// MOTOR CONTROL (TB6612FNG MOSFET: IN1=IN2=HIGH -> Short Brake on stop)
void driveMotor(uint8_t en, uint8_t inA, uint8_t inB, int speed) {
  if (speed > 0) {
    digitalWrite(inA, HIGH);
    digitalWrite(inB, LOW);
    analogWrite(en, constrain(speed, 0, 255));
  } else if (speed < 0) {
    digitalWrite(inA, LOW);
    digitalWrite(inB, HIGH);
    analogWrite(en, constrain(-speed, 0, 255));
  } else {
    digitalWrite(inA, HIGH);
    digitalWrite(inB, HIGH);
    analogWrite(en, 0);
  }
}

void setMotors(int leftSpeed, int rightSpeed) {
  driveMotor(mls, mld1, mld2, leftSpeed);
  driveMotor(mrs, mrd1, mrd2, rightSpeed);
}

// Maps a discrete RL action onto wheel commands.
void executeAction(int action) {
  switch (action) {
    case actForward:
      setMotors(ds, ds); 
      break;
    case actPivotRight:
      setMotors(ts, -ts);  
      break; 
    case actPivotLeft:   
      setMotors(-ts, ts);  
      break; 
    case actReverse:      
      setMotors(-ds, -ds); 
      break;
    default:               
      setMotors(0, 0);       
      break;
  }
}

// SERVO SWEEP (Complementary: Left 0..90 deg, Right 90..180 deg simultaneously)
void advanceServos(){
  servoAngle += servoDir * sStepDeg;
  if (servoAngle >= sMaxDeg) { 
    servoAngle = sMaxDeg; 
    servoDir = -1; 
  }
  if (servoAngle <= sMinDeg){ 
    servoAngle = sMinDeg;
    servoDir =  1; 
  }

  servoLeft.write(servoAngle);
  servoRight.write(90 + servoAngle);
}

// NON-BLOCKING ULTRASONIC RANGING
void startTrigger(uint8_t trigPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(trigWid);
  digitalWrite(trigPin, LOW);
  trigTimeUs = micros();
  echoSeen = false;
}

bool pollEcho(uint8_t echoPin, int &distOut) {
  unsigned long nowUs = micros();

  if (!echoSeen) {
    if (digitalRead(echoPin) == HIGH) {
      echoSeen = true;
      echoStartUs = nowUs;
    }
    else if (nowUs - trigTimeUs > echoTimeout) {
      distOut = maxDist; 
      return true;
    }
  } 
  else {
    if (digitalRead(echoPin) == LOW) {
      unsigned long cm = (nowUs - echoStartUs) / 58UL;   
      distOut = (cm > maxDist) ? maxDist : (int)cm;
      return true;
    } 
    else if (nowUs - echoStartUs > echoTimeout) {
      distOut = maxDist;
      return true;
    }
  }
  return false;
}

int sectorMinDist(const int sectors[], const unsigned long times[], int latestDist) {
  unsigned long now = millis();
  int best = maxDist + 1;
  for (int i = 0; i < nSectors; i++) {
    if (times[i] > 0 && (now - times[i]) <= sectorExpiryMs) {
      if (sectors[i] < best) best = sectors[i];
    }
  }
  return (best <= maxDist) ? best : latestDist;
}

void updateSensors() {
  int d;
  switch (sensorStage) {
    case stSettle:
      if (millis() - gapStartMs >= servoSettleMs) {
        sensorStage = stTrigL;
      }
      break;

    case stTrigL:
      startTrigger(u1Trig);
      sensorStage = stEchoL;
      break;

    case stEchoL:
      if (pollEcho(u1Echo, d)) {
        int sec = getSector(servoAngle);
        leftSectors[sec] = d;
        leftSectorTime[sec] = millis();
        distLeftCm = sectorMinDist(leftSectors, leftSectorTime, d);
        gapStartMs = millis();
        sensorStage = stGapL;
      }
      break;

    case stGapL:
      if (millis() - gapStartMs >= u1U2Gap) sensorStage = stTrigR;
      break;

    case stTrigR:
      startTrigger(u2Trig);
      sensorStage = stEchoR;
      break;

    case stEchoR:
      if (pollEcho(u2Echo, d)) {
        int sec = getSector(90 + servoAngle);
        rightSectors[sec] = d;
        rightSectorTime[sec] = millis();
        distRightCm = sectorMinDist(rightSectors, rightSectorTime, d);
        gapStartMs = millis();
        sensorStage = stGapR;
      }
      break;

    case stGapR:
      if (millis() - gapStartMs >= u1U2Gap) {
        advanceServos();
        gapStartMs = millis();
        sensorStage = stSettle;
      }
      break;
  }
}

// Q-LEARNING
int getSector(int angle) {
  int rel = (angle <= 90) ? angle : (180 - angle); // 0=outward side, 90=straight ahead
  if (rel < 30) return 0; // Zone 0: Outer flank (L: 0-29, R: 180-151)
  if (rel < 60) return 1; // Zone 1: Diagonal    (L: 30-59, R: 150-121)
  return 2;               // Zone 2: Forward     (L: 60-90, R: 120-90)
}

int getBand(int dist) {
  if (dist > bandFar)    return 0;  // Far
  if (dist > bandMedium) return 1;  // Medium
  if (dist > bandClose)  return 2;  // Close
  return 3;                         // Critical
}

int readState() {
  int rawLeftBand  = getBand(distLeftCm);
  int rawRightBand = getBand(distRightCm);
  unsigned long now = millis();

  if (rawLeftBand > filteredLeftBand) {
    filteredLeftBand = rawLeftBand;
    leftDangerTime = now;
  } else if (rawLeftBand < filteredLeftBand) {
    if (now - leftDangerTime >= hysteresisHold) {
      filteredLeftBand = rawLeftBand;
    }
  } else {
    leftDangerTime = now;
  }

  if (rawRightBand > filteredRightBand) {
    filteredRightBand = rawRightBand;
    rightDangerTime = now;
  } else if (rawRightBand < filteredRightBand) {
    if (now - rightDangerTime >= hysteresisHold) {
      filteredRightBand = rawRightBand;
    }
  } else {
    rightDangerTime = now;
  }

  return filteredLeftBand * 4 + filteredRightBand;   // 0 .. 15
}

void initQTable(float initialVal) {
  for (int s = 0; s < nState; s++) {
    stateVisits[s] = 0;
    for (int a = 0; a < nAction; a++) {
      qTable[s][a] = initialVal;
    }
  }
}

float computePivotReward(int prevPrimaryBand, int prevSecondaryBand, int nextPrimaryBand, int prevPrimaryCm, int currPrimaryCm) {
  if (prevPrimaryBand == 0 && prevSecondaryBand == 0) return -6.0f;
  if (prevPrimaryBand >= 2 && prevPrimaryBand >= prevSecondaryBand) {
    if (nextPrimaryBand < prevPrimaryBand) return 55.0f;
    float progress = (float)(currPrimaryCm - prevPrimaryCm) * 0.25f;
    if (progress < 0.0f) progress = 0.0f;
    if (progress > 10.0f) progress = 10.0f;
    return 24.0f + progress;
  }
  if (prevPrimaryBand == 1 && prevPrimaryBand >= prevSecondaryBand) {
    return (nextPrimaryBand == 0) ? 8.0f : 2.0f;
  }
  return -35.0f;
}

float getReward(int prevState, int newState, int action, int prevDistL, int prevDistR, int currDistL, int currDistR) {
  int prevL = prevState / 4;
  int prevR = prevState % 4;
  int nextL = newState / 4;
  int nextR = newState % 4;

  int prevMax = (prevL > prevR) ? prevL : prevR;
  int nextMax = (nextL > nextR) ? nextL : nextR;
  int prevSum = prevL + prevR;
  int nextSum = nextL + nextR;
  bool wasDualCrit = (prevL == 3 && prevR == 3);
  bool isDualCrit  = (nextL == 3 && nextR == 3);

  if (action == actForward) {
    if (isDualCrit) return -100.0f;
    if (nextMax >= 2) return -55.0f;
    if (prevMax == 0) return 14.0f;
    return 10.0f;
  }

  if (action == actPivotRight) {
    return computePivotReward(prevL, prevR, nextL, prevDistL, currDistL);
  }

  if (action == actPivotLeft) {
    return computePivotReward(prevR, prevL, nextR, prevDistR, currDistR);
  }

  // actReverse
  if (wasDualCrit) return (nextSum < prevSum) ? 50.0f : 35.0f;
  if (prevL >= 2 && prevR >= 2) return (nextSum < prevSum) ? 35.0f : 20.0f;
  if (prevMax >= 2) return 12.0f;
  if (prevL == 1 && prevR == 1) return -4.0f;
  if (prevL == 0 && prevR == 0) return -15.0f;
  return -8.0f;
}

float getStateEpsilon(int state) {
  if (exploitMode) return 0.0f;
  float eps = 1.0f / sqrtf(1.0f + (float)stateVisits[state] * 0.25f);
  return (eps < epMin) ? epMin : eps;
}

int mirrorState(int state) {
  return (state % 4) * 4 + (state / 4);
}

int mirrorAction(int action) {
  if (action == actPivotRight) return actPivotLeft;
  if (action == actPivotLeft)  return actPivotRight;
  return action;
}

float maxQ(int state) {
  float m = qTable[state][0];
  for (int a = 1; a < nAction; a++) {
    if (qTable[state][a] > m) m = qTable[state][a];
  }
  return m;
}

int bestAction(int state) {
  float m = maxQ(state);
  int candidates[nAction];
  int count = 0;
  for (int a = 0; a < nAction; a++) {
    if (fabs(qTable[state][a] - m) < 1e-5f) {
      candidates[count++] = a;
    }
  }
  return (count > 0) ? candidates[random(0, count)] : 0;
}

int chooseAction(int state) {
  float r = random(0, 1000) / 1000.0f;
  if (r < epsilon){
    return random(0, nAction);
  }
  return bestAction(state);
}

void beginAction() {
  if (!exploitMode && stateVisits[currentState] < 65535U) {
    stateVisits[currentState]++;
  }
  epsilon = getStateEpsilon(currentState);
  prevDistLeftCm = distLeftCm;
  prevDistRightCm = distRightCm;
  currentAction = chooseAction(currentState);
  if (currentAction != actForward) {
    // Invalidate pre-turn sector cache so post-pivot readings reflect the new heading
    for (int i = 0; i < nSectors; i++) {
      leftSectorTime[i] = 0;
      rightSectorTime[i] = 0;
    }
  }
  executeAction(currentAction);
  actionStartMs = millis();
  actionActive  = true;
}

//LEARNING AGENT STATE MACHINE:
void updateAgent() {
  if (!actionActive) { 
    currentState = readState();
    beginAction();
    return;
  }

  if (millis() - actionStartMs < actionDur){
    return;
  }   
  
  int currDistL = distLeftCm;
  int currDistR = distRightCm;
  int newState = readState();                       
  float reward = getReward(currentState, newState, currentAction, prevDistLeftCm, prevDistRightCm, currDistL, currDistR);

  float oldQ = qTable[currentState][currentAction];
  float target = reward + gamma * maxQ(newState);
  qTable[currentState][currentAction] = oldQ + alpha * (target - oldQ);

  int mPrevState = mirrorState(currentState);
  int mNewState  = mirrorState(newState);
  int mAction    = mirrorAction(currentAction);
  if (mPrevState != currentState || mNewState != newState) {
    float mOldQ   = qTable[mPrevState][mAction];
    float mTarget = reward + gamma * maxQ(mNewState);
    qTable[mPrevState][mAction] = mOldQ + (alpha * 0.5f) * (mTarget - mOldQ);
  }

  //Dashboard Telemetry (HC-05 SoftwareSerial only; pins 0/1 reserved for GPIO)
  emitTelemetry(reward);

  currentState = newState;
  beginAction();
}

void emitTelemetry(float reward) {
  btSerial.print("TELEMETRY,");
  btSerial.print(distLeftCm); btSerial.print(",");
  btSerial.print(distRightCm); btSerial.print(",");
  btSerial.print(currentState); btSerial.print(",");
  btSerial.print(currentAction); btSerial.print(",");
  btSerial.print(reward); btSerial.print(",");
  btSerial.print(epsilon); btSerial.print(",");
  btSerial.print(qTable[currentState][actForward]); btSerial.print(",");
  btSerial.print(qTable[currentState][actPivotRight]); btSerial.print(",");
  btSerial.print(qTable[currentState][actPivotLeft]); btSerial.print(",");
  btSerial.println(qTable[currentState][actReverse]);
}

//EEPROM save
void saveQTable() {
  uint32_t magic = eepromMagic;
  EEPROM.put(eepromAddr, magic);
  EEPROM.put(eepromAddr + sizeof(magic), qTable);
  btSerial.println("Q-table saved to EEPROM");
  
  //LED feedback
  blinkTargetPin = ledGreen;
  blinkFlashesLeft = 6;
  lastBlinkTime = millis();
  currentBlinkState = true;
  digitalWrite(ledRed, LOW);
  digitalWrite(ledYellow, LOW);
  digitalWrite(ledGreen, HIGH);
}

void wipeQTable() {
  for (unsigned int i = 0; i < sizeof(uint32_t) + sizeof(qTable); i++) {
    EEPROM.update(eepromAddr + i, 0xFF);
  }
  
  initQTable(qOptimisticInit);
  for (int i = 0; i < nSectors; i++) {
    leftSectors[i] = maxDist;
    rightSectors[i] = maxDist;
    leftSectorTime[i] = 0;
    rightSectorTime[i] = 0;
  }
  filteredLeftBand = 0;
  filteredRightBand = 0;
  epsilon = epStart;
  exploitMode = false;
  actionActive = false;
  setMotors(0, 0);
  
  btSerial.println("EEPROM Wiped. Learning restarted from scratch.");
  
  //LED feedback
  blinkTargetPin = ledRed;
  blinkFlashesLeft = 6;
  lastBlinkTime = millis();
  currentBlinkState = true;
  digitalWrite(ledGreen, LOW);
  digitalWrite(ledYellow, LOW);
  digitalWrite(ledRed, HIGH);
}

bool loadQTable() {
  uint32_t magic = 0;
  EEPROM.get(eepromAddr, magic);
  if (magic != eepromMagic) {
    return false;
  }

  float tmp[nState][nAction];
  EEPROM.get(eepromAddr + sizeof(magic), tmp);

  for (int s = 0; s < nState; s++) {
    for (int a = 0; a < nAction; a++) {
      float v = tmp[s][a];
      if (isnan(v) || isinf(v) || fabs(v) > qValidLimit){
        return false;
      }
    }
  }
  memcpy(qTable, tmp, sizeof(qTable));
  return true;
}

void updateSerialCommands() {
  while (btSerial.available() > 0) {
    char cmd = (char)btSerial.read();
    if (cmd == 'S' || cmd == 's') {
      saveQTable();
    } else if (cmd == 'W' || cmd == 'w') {
      wipeQTable();
    }
  }
}

bool pollButtonPressed(uint8_t pin, int &lastRaw, int &stableState, unsigned long &lastChange) {
  bool pressed = false;
  int raw = digitalRead(pin);
  if (raw != lastRaw) {
    lastChange = millis();
  }
  if ((millis() - lastChange) >= debounce && raw != stableState) {
    stableState = raw;
    if (stableState == LOW) {
      pressed = true;
    }
  }
  lastRaw = raw;
  return pressed;
}

// Non-blocking debounce for both SAVE and WIPE switches
void updateButtons() {
  if (pollButtonPressed(saveButton, lastRawSave, stableSave, lastSaveChange)) {
    saveQTable();
  }
  if (pollButtonPressed(wipeButton, lastRawWipe, stableWipe, lastWipeChange)) {
    wipeQTable();
  }
}

// Update the physical LEDs to show the real-time sensor state
void updateLEDs() {
  // Override for non-blocking blink sequences
  if (blinkFlashesLeft > 0) {
    if (millis() - lastBlinkTime >= blinkInterval) {
      lastBlinkTime = millis();
      currentBlinkState = !currentBlinkState;
      digitalWrite(blinkTargetPin, currentBlinkState ? HIGH : LOW);
      blinkFlashesLeft--;
    }
    return; 
  }

  // Normal environmental LED tracking using the new 16-state band math
  int rtState = readState();
  int leftBand = rtState / 4;
  int rightBand = rtState % 4;

  if (leftBand <= 1 && rightBand <= 1) { // Both sides are Clear/Far
    digitalWrite(ledGreen, HIGH);
    digitalWrite(ledYellow, LOW);
    digitalWrite(ledRed, LOW);
  } 
  else if (leftBand == 3 && rightBand == 3) { // Both sides Critical
    digitalWrite(ledGreen, LOW);
    digitalWrite(ledYellow, LOW);
    digitalWrite(ledRed, HIGH);
  } 
  else { // Mixed states / Danger
    digitalWrite(ledGreen, LOW);
    digitalWrite(ledYellow, HIGH);
    digitalWrite(ledRed, LOW);
  }
}

void setup() {
  btSerial.begin(serialBaud);

  // Mix floating/sensor ADC readings with micros() so PRNG seed varies across boots
  uint32_t seed = micros();
  for (int i = 0; i < 8; i++) {
    seed = (seed << 3) ^ (uint32_t)analogRead(A1) ^ (uint32_t)analogRead(A3) ^ micros();
  }
  randomSeed(seed);

  // Motors
  pinMode(mls, OUTPUT); 
  pinMode(mld1, OUTPUT); 
  pinMode(mld2, OUTPUT);
  pinMode(mrs, OUTPUT); 
  pinMode(mrd1, OUTPUT);
  pinMode(mrd2, OUTPUT);
  setMotors(0, 0);

  // Sensors
  pinMode(u1Trig, OUTPUT);
  digitalWrite(u1Trig, LOW);
  pinMode(u1Echo, INPUT);
  pinMode(u2Trig, OUTPUT);
  digitalWrite(u2Trig, LOW);
  pinMode(u2Echo, INPUT);

  // Buttons & LEDs
  pinMode(saveButton, INPUT_PULLUP);
  pinMode(wipeButton, INPUT_PULLUP);
  lastSaveChange = millis();
  lastWipeChange = millis();
  pinMode(ledRed, OUTPUT);
  pinMode(ledYellow, OUTPUT);
  pinMode(ledGreen, OUTPUT);

  // Servos (complementary: Left 0..90 deg, Right 90..180 deg)
  servoLeft.attach(sl);
  servoRight.attach(sr);
  servoLeft.write(sMinDeg);
  servoRight.write(90 + sMinDeg);
  gapStartMs = millis();
  sensorStage = stSettle;

  initQTable(qOptimisticInit);
  if (loadQTable()) {
    epsilon     = 0.0f;       
    exploitMode = true;
    btSerial.println("Loaded Q-table from EEPROM (exploit mode)");
    digitalWrite(ledYellow, HIGH); delay(500); digitalWrite(ledYellow, LOW);
  } 
  else {
    epsilon     = epStart;
    exploitMode = false;
    btSerial.println("No valid Q-table found (learning from scratch)");
    digitalWrite(ledRed, HIGH); delay(500); digitalWrite(ledRed, LOW);
  }
}

void loop() {
  updateSensors();        // Machine 1: pings + complementary servo sweep (L:0-90, R:90-180)
  updateButtons();        // Machine 3: EEPROM save/wipe on press
  updateSerialCommands(); // Remote save/wipe commands over HC-05 / UART
  updateLEDs();           // Machine 4: Visual State Indicator & Blinker
  updateAgent();          // Machine 2: act/observe/Bellman update & Telemetry stream
}
