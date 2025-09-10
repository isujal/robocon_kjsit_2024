#include <Encoder.h>
#include <math.h>

// Define encoder pins
Encoder encoder1(2, 3);  // Replace with your pin numbers
Encoder encoder2(4, 5);
Encoder encoder3(6, 7);
Encoder encoder4(8, 9);

// Define constants for mecanum wheel kinematics
double wheelRadius = 0.05;  // Replace with your wheel radius in meters
double encoderResolution = 360.0;  // Number of encoder counts per revolution
double wheelSeparationX = 0.2;  // Distance between the front and rear wheels
double wheelSeparationY = 0.2;  // Distance between the left and right wheels

// Variables for robot pose (X, Y, Theta)
double robotX = 0.0;
double robotY = 0.0;
double robotTheta = 0.0;

void setup() {
  // Initialize encoder library
  encoder1.write(0);
  encoder2.write(0);
  encoder3.write(0);
  encoder4.write(0);
}

void loop() {
  // Read encoder values
  long encoder1Value = encoder1.read();
  long encoder2Value = encoder2.read();
  long encoder3Value = encoder3.read();
  long encoder4Value = encoder4.read();

  // Calculate wheel displacements
  double d1 = (encoder1Value / encoderResolution) * 2.0 * PI * wheelRadius;
  double d2 = (encoder2Value / encoderResolution) * 2.0 * PI * wheelRadius;
  double d3 = (encoder3Value / encoderResolution) * 2.0 * PI * wheelRadius;
  double d4 = (encoder4Value / encoderResolution) * 2.0 * PI * wheelRadius;

  // Calculate robot motion
  double dx = (d1 + d2 + d3 + d4) / 4.0;
  double dy = (-d1 + d2 + d3 - d4) / 4.0;
  double dtheta = (-d1 + d2 - d3 + d4) / (4.0 * (wheelSeparationX + wheelSeparationY));

  // Update robot pose
  robotTheta += dtheta;
  if (robotTheta > 2.0 * PI) {
    robotTheta -= 2.0 * PI;
  } else if (robotTheta < 0) {
    robotTheta += 2.0 * PI;
  }

  robotX += dx * cos(robotTheta) - dy * sin(robotTheta);
  robotY += dx * sin(robotTheta) + dy * cos(robotTheta);

  // Print robot pose
  Serial.print("X: ");
  Serial.print(robotX);
  Serial.print("\tY: ");
  Serial.print(robotY);
  Serial.print("\tTheta: ");
  Serial.println(robotTheta);

  // Reset encoder values periodically or as needed
  // encoder1.write(0);
  // encoder2.write(0);
  // encoder3.write(0);
  // encoder4.write(0);

  // Perform PID control or other actions here
}
