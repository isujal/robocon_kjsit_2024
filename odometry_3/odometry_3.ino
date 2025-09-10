#include <PID_v1.h>

// Define motor control pins
int frontLeftMotorPWM = 3;
int frontLeftMotorDirection = 2;
int frontRightMotorPWM = 5;
int frontRightMotorDirection = 4;
int rearLeftMotorPWM = 6;
int rearLeftMotorDirection = 7;
int rearRightMotorPWM = 9;
int rearRightMotorDirection = 8;

double targetValue;

// Define encoder pins and variables
int encoderFrontLeftA = 18;
int encoderFrontLeftB = 19;
int encoderFrontRightA = 20;
int encoderFrontRightB = 21;
int encoderRearLeftA = 22;
int encoderRearLeftB = 23;
int encoderRearRightA = 24;
int encoderRearRightB = 25;

volatile long encoderFrontLeftCount = 0;
volatile long encoderFrontRightCount = 0;
volatile long encoderRearLeftCount = 0;
volatile long encoderRearRightCount = 0;

// Define PID parameters
double Kp = 1.0;
double Ki = 0.0;
double Kd = 0.0;

// Create PID objects
PID pidFrontLeft(&encoderFrontLeftCount, &frontLeftMotorPWM, &targetValue, Kp, Ki, Kd, DIRECT);
PID pidFrontRight(&encoderFrontRightCount, &frontRightMotorPWM, &targetValue, Kp, Ki, Kd, DIRECT);
PID pidRearLeft(&encoderRearLeftCount, &rearLeftMotorPWM, &targetValue, Kp, Ki, Kd, DIRECT);
PID pidRearRight(&encoderRearRightCount, &rearRightMotorPWM, &targetValue, Kp, Ki, Kd, DIRECT);

void setup() {
  // Initialize motor control pins
  pinMode(frontLeftMotorPWM, OUTPUT);
  pinMode(frontLeftMotorDirection, OUTPUT);
  pinMode(frontRightMotorPWM, OUTPUT);
  pinMode(frontRightMotorDirection, OUTPUT);
  pinMode(rearLeftMotorPWM, OUTPUT);
  pinMode(rearLeftMotorDirection, OUTPUT);
  pinMode(rearRightMotorPWM, OUTPUT);
  pinMode(rearRightMotorDirection, OUTPUT);

  // Attach encoder interrupt pins
  attachInterrupt(digitalPinToInterrupt(encoderFrontLeftA), updateFrontLeftEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoderFrontRightA), updateFrontRightEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoderRearLeftA), updateRearLeftEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoderRearRightA), updateRearRightEncoder, CHANGE);

  // Set PID output limits if needed
  // pidFrontLeft.SetOutputLimits(minOutput, maxOutput);
  // pidFrontRight.SetOutputLimits(minOutput, maxOutput);
  // pidRearLeft.SetOutputLimits(minOutput, maxOutput);
  // pidRearRight.SetOutputLimits(minOutput, maxOutput);

  // Initialize PID objects
  pidFrontLeft.SetMode(AUTOMATIC);
  pidFrontRight.SetMode(AUTOMATIC);
  pidRearLeft.SetMode(AUTOMATIC);
  pidRearRight.SetMode(AUTOMATIC);
}

void loop() {
  // Calculate desired values based on your balancing logic
  targetValue = calculateTargetValue(); // Replace with your code to calculate the target value

  // Update PID setpoints
  pidFrontLeft.SetSetpoint(targetValue);
  pidFrontRight.SetSetpoint(targetValue);
  pidRearLeft.SetSetpoint(targetValue);
  pidRearRight.SetSetpoint(targetValue);

  // Update PID loops
  pidFrontLeft.Compute();
  pidFrontRight.Compute();
  pidRearLeft.Compute();
  pidRearRight.Compute();

  // Motor control based on PID output
  // Implement your motor control logic here
  // Example: adjustMotorSpeed(frontLeftMotorPWM, pidFrontLeftOutput);
  // Implement similar logic for other motors

  delay(10); // Add a small delay to control the PID update rate
}

void updateFrontLeftEncoder() {
  static int lastFrontLeftB = LOW;
  int frontLeftB = digitalRead(encoderFrontLeftB);

  if (lastFrontLeftB == LOW && frontLeftB == HIGH) {
    encoderFrontLeftCount++;
  }
  lastFrontLeftB = frontLeftB;
}

void updateFrontRightEncoder() {
  static int lastFrontRightB = LOW;
  int frontRightB = digitalRead(encoderFrontRightB);

  if (lastFrontRightB == LOW && frontRightB == HIGH) {
    encoderFrontRightCount++;
  }
  lastFrontRightB = frontRightB;
}

void updateRearLeftEncoder() {
  static int lastRearLeftB = LOW;
  int rearLeftB = digitalRead(encoderRearLeftB);

  if (lastRearLeftB == LOW && rearLeftB == HIGH) {
    encoderRearLeftCount++;
  }
  lastRearLeftB = rearLeftB;
}

void updateRearRightEncoder() {
  static int lastRearRightB = LOW;
  int rearRightB = digitalRead(encoderRearRightB);

  if (lastRearRightB == LOW && rearRightB == HIGH) {
    encoderRearRightCount++;
  }
  lastRearRightB = rearRightB;
}

double calculateTargetValue() {
  // Implement your logic to calculate the target value for balance
  // This could be based on sensor data, gyroscope, or other inputs
}
