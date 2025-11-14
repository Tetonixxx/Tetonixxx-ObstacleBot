#include <AFMotor.h>
#include <Servo.h>

// Motors
AF_DCMotor motorLeft(1);
AF_DCMotor motorRight(2);

// Servo
Servo scanServo;

// Ultrasonic pins
#define TRIG A1
#define ECHO A2

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  long distance = duration * 0.034 / 2;

  if (distance == 0 || distance > 400) return 400;
  return distance;
}

void driveForward() {
  motorLeft.setSpeed(180);
  motorRight.setSpeed(180);
  motorLeft.run(FORWARD);
  motorRight.run(FORWARD);
}

void stopMotors() {
  motorLeft.run(RELEASE);
  motorRight.run(RELEASE);
}

void turnLeft() {
  motorLeft.setSpeed(180);
  motorRight.setSpeed(180);
  motorLeft.run(BACKWARD);
  motorRight.run(FORWARD);
  delay(400);
}

void turnRight() {
  motorLeft.setSpeed(180);
  motorRight.setSpeed(180);
  motorLeft.run(FORWARD);
  motorRight.run(BACKWARD);
  delay(400);
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  scanServo.attach(10);
  scanServo.write(90);
  delay(500);
}

void loop() {

  long front = getDistance();

  if (front > 30) {
    driveForward();
    return;
  }

  stopMotors();
  delay(200);

  scanServo.write(20);
  delay(400);
  long left = getDistance();

  scanServo.write(160);
  delay(400);
  long right = getDistance();

  scanServo.write(90);
  delay(200);

  if (left > right) {
    turnLeft();
  } else {
    turnRight();
  }

  delay(200);
}
