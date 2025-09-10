#include <Servo.h>

// Define motor control pins
const int enaPin = 5; // Enable pin
const int in1Pin = 4; // IN1 pin
const int in2Pin = 7; // IN2 pin

// Create servo object
Servo myservo;

// Define constants
const int forwardSpeed = 150;  // Adjust this value for desired speed
const int backwardSpeed = -150; // Negative speed for reverse
const int turnDelay = 1000;     // Time in milliseconds to turn (adjust as needed)
const int moveDelay = 2000;     // Time in milliseconds to move straight

void setup() {
  // Initialize motor control pins as outputs
    pinMode(enaPin, OUTPUT);
  pinMode(in1Pin, OUTPUT);
  pinMode(in2Pin, OUTPUT);

  // Attach servo to the servoPin
  myservo.attach(6);
  //  servoMotor.write(90);

  Serial.begin(115200);
}

void loop() {
  // Drive in a square pattern

  // Forward
  drive(forwardSpeed);
  delay(moveDelay);

  // Turn right
  turn(90);
  delay(turnDelay);

  // Forward
  drive(forwardSpeed);
  delay(moveDelay);

  // Turn right
  turn(90);
  delay(turnDelay);

  // Forward
  drive(forwardSpeed);
  delay(moveDelay);

  // Turn right
  turn(90);
  delay(turnDelay);

  // Forward
  drive(forwardSpeed);
  delay(moveDelay);

  // Stop the robot
  drive(0);
  delay(1000); // Pause for 1 second
}

void drive(int power) {
  digitalWrite(in1Pin, HIGH);
  digitalWrite(in2Pin, LOW);
  analogWrite(enaPin, power); // Full speed

  if (power == 0) {
    digitalWrite(enaPin, LOW);
  }
}

void turn(int angle) {
  // Set the servo angle to turn the robot
  myservo.write(90 + angle);
  delay(500); // Allow time for the servo to turn
  myservo.write(90); // Set servo back to the center position
}
