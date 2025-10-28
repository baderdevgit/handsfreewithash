#include <Arduino.h>
#include <ESP32Servo.h>

void moveServoSmooth(Servo &servo, int start, int end, int stepDelay);

Servo trayServo;
Servo cigServo;

const int IR_PIN = 25;

const int cigServoBottomPos = 90;
const int cigServoTopPos   = 150;
const int cigServoBetweenPos = 120;
const int cigServoAshTrayPos = 80;

const int trayServoDownPos = 180;
const int trayServoTopPos   = 120;
const int trayServoBetweenPos = 140;

bool lastIRState = HIGH; // assume no detection at startup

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

  trayServo.attach(27);
  cigServo.attach(26);

  trayServo.write(trayServoDownPos);
  cigServo.write(cigServoBottomPos);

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

  delay(50); // debounce/stability delay
}
