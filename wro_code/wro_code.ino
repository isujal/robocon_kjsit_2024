#include <Servo.h>
#include "Wire.h"
#include <MPU6050_light.h>

// // TCS230 or TCS3200 pins wiring to Arduino
// #define S0 13
// #define S1 12
// #define S2 11
// #define S3 10
// #define sensorOut 9

int turnCounter = 0;

const int triggerPin1 = 9; // Analog output pin for the first ultrasonic sensor
const int echoPin1 = 8;    // Analog input pin for the first ultrasonic sensor
const int triggerPin2 = 11; // Analog output pn for the second ultrasonic sensor
const int echoPin2 = 10;    // Analog input pin for the second ultrasonic sensor


// Stop logic
int timeIsBoring;
int startedTimeBoring = 0;

//Flags
int usHasRun1 = 0, usHasRun2 = 0;
int lastRunTime = 0;

const int enaPin = 4; // Enable pin
const int in1Pin = 3; // IN1 pin
const int in2Pin = 5; // IN2 pin

// Stores frequency read by the photodiodes
int redFrequency = 0;
int greenFrequency = 0;
int blueFrequency = 0;

int O_lowerRed = 10;
int O_upperRed = 81;
int O_lowerGreen = 50;
int O_upperGreen = 170;
int O_lowerBlu = 55;
int O_upperBlu = 170;

int B_lowerRed = 55;
int B_upperRed = 200;
int B_lowerGreen = 30;
int B_upperGreen = 140;
int B_lowerBlu = 10;
int B_upperBlu = 120;

int orangeDetected = 0;
int blueDetected = 0;
int orangeFlag = 0;
int blueFlag = 0;

int ultrasound1OOB = 0;
int ultrasound2OOB = 0;

float distance1;
float distance2;


Servo servoMotor;

MPU6050 mpu(Wire);

unsigned long timer = 0;

float globalAngle;

float totalError_gyro = 0;
float prevError_gyro = 0;

float totalError_us = 0;
float prevError_us = 0;

float totalError = 0;
float prevError = 0;

float setpoint = 0;

bool codeExecuted = false;
int counter = 0;

unsigned long startTime;

int leftFlag = 0;
int rightFlag = 0;

void setup() {
  // Setting the outputs

  pinMode(enaPin, OUTPUT);
  pinMode(in1Pin, OUTPUT);
  pinMode(in2Pin, OUTPUT);


  pinMode(triggerPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(triggerPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  servoMotor.attach(6);
  //  servoMotor.write(90);

  Serial.begin(115200);
  Wire.begin();

  byte status = mpu.begin();
  Serial.print(F("MPU6050 status: "));
  Serial.println(status);
  while (status != 0) { } // stop everything if could not connect to MPU6050

  Serial.println(F("Calculating offsets, do not move MPU6050"));
  delay(1000);
  // mpu.upsideDownMounting = true; // uncomment this line if the MPU6050 is mounted upside-down
  mpu.calcOffsets(); // gyro and accelero
  Serial.println("Done!\n");

  startTime = millis();
}



float readDistance(int triggerPin, int echoPin) {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(5);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(7);
  digitalWrite(triggerPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  float distance = (duration * 0.0344827586) / 2;

  return distance;
}

// void colorSense() {
//   redRead();
//   greenRead();
//   blueRead();
//   // Serial.println(" ");
//   if (O_lowerRed < redFrequency && redFrequency < O_upperRed && O_lowerGreen < greenFrequency && greenFrequency < O_upperGreen && O_lowerBlu < blueFrequency && blueFrequency < O_upperBlu ) {
//     orangeDetected = 1;
//     //      Serial.println("-1");
//   }

//   else if (B_lowerRed < redFrequency && redFrequency < B_upperRed && B_lowerGreen < greenFrequency && greenFrequency < B_upperGreen && B_lowerBlu < blueFrequency && blueFrequency < B_upperBlu) {
//     blueDetected = 1;
//     //    Serial.println("1");
//   }
//   else
//   {
//     blueDetected = 0;
//     orangeDetected = 0;
//     //  Serial.println("0");
//   }
// }

void updateFlags() {
    // Serial.print("Orange Flag: ");
    // Serial.println(orangeFlag);
    // Serial.print("Orange Detected: ");
    // Serial.println(orangeDetected);
    // Serial.print("Blue Flag: ");
    // Serial.println(blueFlag);
    // Serial.print("Blue Detected: ");
    // Serial.println(blueDetected);
  // if (orangeFlag == 0 && orangeDetected == 1) {
  //   orangeFlag = 1;
  //   // setpoint = setpoint - 90;
  //   counter++;
  // }
  // else if (blueFlag == 0 && blueDetected == 1) {
  //   blueFlag = 1;
    
  // }
  // else if (blueFlag == 1 && blueDetected == 0) {
  //   orangeFlag = 0;
  //   blueFlag = 0;
  // }

  if (leftFlag == 0 && ultrasound1OOB == 1 && usHasRun1 == 0){
    startTime = millis();
    setpoint = setpoint - 90;
    rightFlag = 1;
    usHasRun1 = 1;
    turnCounter++;
  }
   else if (rightFlag == 0 && ultrasound2OOB == 1 && usHasRun2 == 0){
     startTime = millis();
    setpoint = setpoint + 90;
    leftFlag = 1;
    usHasRun2 = 1;
    turnCounter++;
  }
  if (millis() - startTime >= 2400){
      usHasRun1 = 0;
      usHasRun2 = 0;
  }
}

void allInOne(float setPoint_ultrasound, float setPoint_gyro) {
  float kp = 1.2;  // Proportional gain
  float ki = 0.00;  // Integral gain
  float kd = 0.8;  // Derivative gain

  float error_us;
    float error_gyro = globalAngle - setPoint_gyro;

float ultrasound_gain = (1/error_gyro)*4;
  if(abs(error_us) < 20){
    ultrasound_gain = (1/error_gyro)*2;
  }

  float gyro_gain = 1;
  if(abs(error_gyro) < 30){
    gyro_gain = 0.3;
  }

  if (ultrasound1OOB == 0 && ultrasound2OOB == 0) {
    error_us = setPoint_ultrasound - (distance2 - distance1);
    // Seri+al.println(error_us);
  }
  else {
    error_us = 0;
  }


  float final_error = error_gyro * gyro_gain + ultrasound_gain * error_us;

  float pTerm = 0;
  float iTerm = 0;
  float dTerm = 0;
  pTerm = kp * final_error;
  totalError += final_error;
  iTerm = ki * totalError;
  dTerm = kd * (final_error - prevError);

  prevError = final_error;

  float controlOutput = pTerm + iTerm + dTerm;

  if (controlOutput > 35) {
    controlOutput = 35;
  }
  else if (controlOutput < -35) {
    controlOutput = -35;
  }

  turn(95 + controlOutput);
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
  servoMotor.write(angle);
}

void ultrasounds() {
  // Read distance from the first ultrasonic sensor
  distance1 = readDistance(triggerPin1, echoPin1);

  // Read distance from the second ultrasonic sensor
  distance2 = readDistance(triggerPin2, echoPin2);

  if (distance1 > 90) {
    ultrasound1OOB = 1;
  }
  else if (distance2 > 90) {
    ultrasound2OOB = 1;
  }
  else {
    ultrasound1OOB = 0;
    ultrasound2OOB = 0;
  }


  //  Serial.println(ultrasound1OOB);
  //  Serial.println(ultrasound2OOB);

  // Print distances to the serial monitor
  // Serial.print(distance1);
  //   Serial.print(",");
  // Serial.println(distance2);
  // Serial.println(" cm");
  // Delay before taking the next reading
}

float getServoAngle() {
  return servoMotor.read();
}

float getAngle() {
  mpu.update();
  float yawAngle = mpu.getAngleZ(); // Get the yaw angle
  // Serial.print("Yaw : ");
  // Serial.println(yawAngle);
  return yawAngle;
}

void loop() {
      Serial.println(setpoint);
  globalAngle = getAngle();
  //  Serial.println(setpoint);
  // colorSense();
  ultrasounds();
  //  alignBot(setpoint);
  allInOne(0, setpoint);
  updateFlags();

  if (turnCounter >= 12 && ultrasound1OOB == 0 && ultrasound2OOB == 0){
    turn(90);
    drive(0);
  }
  else{
  drive(200);
  }
}
