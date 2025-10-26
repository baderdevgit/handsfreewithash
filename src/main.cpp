#include <Arduino.h>
#include <ESP32Servo.h>

Servo trayServo;
Servo cigServo;

const int IR_PIN = 25;

const int cigServoBottomPos = 90;
const int cigServoTopPos   = 150;

const int trayServoDownPos = 180;
const int trayServoTopPos   = 120;
const int trayServoBetweenPos = 140;

bool lastIRState = HIGH; // assume no detection at startup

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
      cigServo.write(cigServoTopPos);
    } else {
      Serial.println("No detection. Returning to starting positions.");
      cigServo.write(cigServoBottomPos);
      trayServo.write(trayServoDownPos);
      delay(500);
      trayServo.write(trayServoTopPos);
      delay(500);
      trayServo.write(trayServoBetweenPos);
      delay(200);
      trayServo.write(trayServoTopPos);
      delay(200);
      trayServo.write(trayServoDownPos);
    }

    // Update last state
    lastIRState = irState;
  }

  delay(50); // debounce/stability delay
}
