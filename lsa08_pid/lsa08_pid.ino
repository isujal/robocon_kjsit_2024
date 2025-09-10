#include <Wire.h>

// PID Parameters
double kp = 1.0; // Proportional constant
double ki = 0.0; // Integral constant
double kd = 0.0; // Derivative constant

// Motor Pins
int leftMotorSpeedPin = 5;
int leftMotorDirectionPin1 = 7;
int leftMotorDirectionPin2 = 8;
int rightMotorSpeedPin = 6;
int rightMotorDirectionPin1 = 9;
int rightMotorDirectionPin2 = 10;

// LAS08 Sensor
const int sensorPin = A0;

// Define variables for PID
double setpoint = 512; // Desired sensor reading (midline)
double input, output;
double error, lastError = 0;
double integral = 0;
double derivative;

void setup() {
  // Motor pins as OUTPUT
  pinMode(leftMotorSpeedPin, OUTPUT);
  pinMode(leftMotorDirectionPin1, OUTPUT);
  pinMode(leftMotorDirectionPin2, OUTPUT);
  pinMode(rightMotorSpeedPin, OUTPUT);
  pinMode(rightMotorDirectionPin1, OUTPUT);
  pinMode(rightMotorDirectionPin2, OUTPUT);

  // Initialize the LAS08 sensor
  Wire.begin(); 
}

void loop() {
  // Read the LAS08 sensor value
  int sensorValue = readLAS08Sensor();

  // Calculate error
  error = setpoint - sensorValue;

  // Calculate PID terms
  integral += error;
  derivative = error - lastError;

  // Calculate the PID output
  output = kp * error + ki * integral + kd * derivative;

  // Store the current error for the next iteration
  lastError = error;

  // Adjust motor speeds based on PID output
  adjustMotorSpeeds(output);

  // Uncomment the following line for debugging
  //Serial.println(sensorValue);
}

int readLAS08Sensor() {
  // Read LAS08 sensor value
  Wire.requestFrom(8, 2); // Request 2 bytes from LAS08 sensor
  while (Wire.available() < 2);
  int sensorValue = Wire.read() << 8 | Wire.read();

  return sensorValue;
}

void adjustMotorSpeeds(double pidOutput) {
  int leftMotorSpeed, rightMotorSpeed;

  // Calculate motor speeds based on PID output
  leftMotorSpeed = 255 - pidOutput;
  rightMotorSpeed = 255 + pidOutput;

  // Ensure motor speeds are within valid range
  leftMotorSpeed = constrain(leftMotorSpeed, 0, 255);
  rightMotorSpeed = constrain(rightMotorSpeed, 0, 255);

  // Set motor directions and speeds
  digitalWrite(leftMotorDirectionPin1, HIGH);
  digitalWrite(leftMotorDirectionPin2, LOW);
  analogWrite(leftMotorSpeedPin, leftMotorSpeed);
  digitalWrite(rightMotorDirectionPin1, HIGH);
  digitalWrite(rightMotorDirectionPin2, LOW);
  analogWrite(rightMotorSpeedPin, rightMotorSpeed);
}
