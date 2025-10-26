#include <Arduino.h>
#include <ESP32Servo.h>

Servo trayServo;
Servo cigServo;

const int cigServoStartingPos = 90;
const int cigServoEndingPos = 150;

const int trayServoStartingPos = 180;
const int trayServoEndingPos = 120;

void setup() {
  trayServo.attach(27);
  cigServo.attach(26);

  trayServo.write(180);
  cigServo.write(90);
}

void loop() {
  // Nothing else needed
}
