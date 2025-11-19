#include <Arduino.h>
#include <ESP32Servo.h>

//method declararions
enum Direction {
  CENTERED,
  LEFT,
  RIGHT
};

Direction getFlameDirection(bool arr[5]);
void moveServoSmooth(Servo &servo, int start, int end, int stepDelay);

//vars
Servo trayServo;
Servo cigServo;
const int trayServoPin = 14;
const int cigServoPin = 27;
const int IR_PIN = 26;
bool lastIRState = HIGH; // assume no detection at startup

//flame module
int flameSensorPins[5] = {25, 33, 32, 35, 34};
Servo flameServo;
const int flameServoPin = 12;
int currentFlameServoAngle = 90;

//const vars
const int cigServoBottomPos = 90;
const int cigServoTopPos   = 150;
const int cigServoBetweenPos = 120;
const int cigServoAshTrayPos = 80;

const int trayServoDownPos = 180;
const int trayServoTopPos   = 120;
const int trayServoBetweenPos = 140;

void moveServoSmooth(Servo &servo, int start, int end, int stepDelay = 15) {
  if (start < end) {
    for (int pos = start; pos <= end; pos++) {
      servo.write(pos);
      delay(stepDelay);
    }
  } else {
    for (int pos = start; pos >= end; pos--) {
      servo.write(pos);
      delay(stepDelay);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);

  trayServo.attach(trayServoPin);
  cigServo.attach(cigServoPin);

  trayServo.write(trayServoDownPos);
  cigServo.write(cigServoBottomPos);

  flameServo.attach(flameServoPin);
  flameServo.write(currentFlameServoAngle);

  for (int i = 0; i < 5; i++) {
    pinMode(flameSensorPins[i], INPUT);
  }

  Serial.println("System ready.");
}

void loop() {
  int irState = digitalRead(IR_PIN);

  // Trigger only when state changes
  if (irState != lastIRState) {
    if (irState == LOW) {
      Serial.println("IR detected! Moving servos to ending positions.");
      trayServo.write(trayServoDownPos);
      // cigServo.write(cigServoTopPos);
      moveServoSmooth(cigServo, cigServoBottomPos, cigServoTopPos, 5);
    } else {
      Serial.println("No detection. Returning to starting positions.");
      flameServo.write(90);
      delay(100);

      cigServo.write(cigServoBottomPos);
      trayServo.write(trayServoDownPos);
      delay(500);

      //move ash tray Up
      moveServoSmooth(trayServo, trayServoDownPos, trayServoTopPos, 7);

      // trayServo.write(trayServoBetweenPos);
      cigServo.write(cigServoBetweenPos);
      delay(200);
      cigServo.write(cigServoAshTrayPos);
      delay(200);
      cigServo.write(cigServoBetweenPos);
      delay(200);
      cigServo.write(cigServoAshTrayPos);
      delay(200);

      //ash tray down
      moveServoSmooth(trayServo, trayServoTopPos, trayServoDownPos, 6);
      cigServo.write(cigServoBottomPos);      
    }

    // Update last state
    lastIRState = irState;
  }
  else if(irState == LOW) //IR sensor is triggered and the cig is up
  {
    bool detectedArray[5] = {0};  
    bool detected = false;

    for (int i = 0; i < 5; i++) {
      int state = digitalRead(flameSensorPins[i]);
      if (state == LOW) { // LOW = flame detected
        // Serial.print("X ");
      } else {
        // Serial.print("O ");
        detected = true;
        detectedArray[i] = true;
      }
    }

    if(!detected)
      return;

    Direction dir = getFlameDirection(detectedArray);
    if(detectedArray[2]) {
      //Middle, do nothing
    }
    else if(dir == LEFT) {
      currentFlameServoAngle += 7;
    } else if(dir == RIGHT) {
      currentFlameServoAngle -= 7;
    }

    if(currentFlameServoAngle > 180)
      currentFlameServoAngle = 180;
    else if(currentFlameServoAngle < 0)
      currentFlameServoAngle = 0;

    flameServo.write(currentFlameServoAngle);
    delay(25);
    return;
  }

  delay(50); // debounce/stability delay
}

Direction getFlameDirection(bool arr[5]) {
  int leftCount = 0;
  int rightCount = 0;

  // left side: index 0,1
  if(arr[0]) leftCount++;
  if(arr[1]) leftCount++;

  // right side: index 3,4
  if(arr[3]) rightCount++;
  if(arr[4]) rightCount++;

  // if the center sensor sees flame strong
  if(arr[2] && leftCount == 0 && rightCount == 0) {
    return CENTERED;
  }

  if(leftCount > rightCount) return LEFT;
  if(rightCount > leftCount) return RIGHT;
  
  return CENTERED;
}
