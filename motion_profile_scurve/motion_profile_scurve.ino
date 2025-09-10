#include <Encoder.h>  // Library for encoder
#include <PID_v1.h>   // Library for PID control

// Define motor and encoder pins
#define MOTOR_PWM_PIN 9
#define MOTOR_DIR_PIN 8
#define ENCODER_A_PIN 2
#define ENCODER_B_PIN 3

// Encoder object
Encoder encoder(ENCODER_A_PIN, ENCODER_B_PIN);

// PID variables
double Setpoint = 0; // Target position
double Input = 0;    // Current position (from encoder)
double Output = 0;   // Motor control output
PID myPID(&Input, &Output, &Setpoint, 1, 0.1, 0.01, DIRECT); // PID parameters

// Define motion profile parameters
double maxSpeed = 100;        // Maximum motor speed (adjust as needed)
double acceleration = 10;     // Acceleration (adjust as needed)
unsigned long profileDuration = 5000;  // Total time for the profile (milliseconds)
unsigned long profileStartTime;  // Profile start time
boolean profileRunning = false;

void setup() {
  // Setup motor control pins
  pinMode(MOTOR_PWM_PIN, OUTPUT);
  pinMode(MOTOR_DIR_PIN, OUTPUT);

  // Initialize serial communication (for debugging)
  Serial.begin(9600);

  // Initialize PID controller
  myPID.SetOutputLimits(-255, 255);  // Adjust as needed
  myPID.SetMode(AUTOMATIC);

  // Set up the S-curve motion profile
  Setpoint = 360;  // Set the target position (in encoder counts)
  profileStartTime = millis();
  profileRunning = true;
}

void loop() {
  if (profileRunning) {
    unsigned long currentTime = millis();
    if (currentTime - profileStartTime < profileDuration) {
      // Calculate the current position from the encoder
      Input = encoder.read();

      // Calculate the time elapsed in the profile
      double timeElapsed = currentTime - profileStartTime;

      // Calculate the desired velocity using the S-curve profile
      double desiredVelocity = calculateSCurveVelocity(timeElapsed, profileDuration, maxSpeed, acceleration);

      // Set the PID setpoint to the desired velocity
      myPID.Setpoint = desiredVelocity;

      // Compute PID control output
      myPID.Compute();

      // Apply the motor control signal
      int motorSpeed = int(Output);
      if (motorSpeed > 0) {
        digitalWrite(MOTOR_DIR_PIN, HIGH); // Set direction
        analogWrite(MOTOR_PWM_PIN, motorSpeed); // Set motor speed
      } else {
        digitalWrite(MOTOR_DIR_PIN, LOW); // Set direction
        analogWrite(MOTOR_PWM_PIN, -motorSpeed); // Set motor speed
      }
    } else {
      // Profile has finished
      analogWrite(MOTOR_PWM_PIN, 0); // Stop the motor
      profileRunning = false;
    }
  }
}

// Function to calculate S-curve velocity profile
double calculateSCurveVelocity(double t, double T, double Vmax, double acceleration) {
  if (t < T / 2.0) {
    return (2.0 * Vmax * t * t * t) / (T * T * T);
  } else {
    return Vmax - (2.0 * Vmax * (t - T) * (t - T) * (t - T)) / (T * T * T);
  }
}
