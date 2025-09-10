#include <Servo.h>
#include "Wire.h"
#include <MPU6050_light.h>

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
  delayMicroseconds(10);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  float distance = (duration * 0.0344827586) / 2;

  return distance;
}

void updateFlags() {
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
  if (millis() - startTime >= 4400){
      usHasRun1 = 0;
      usHasRun2 = 0;
  }
}

float alignBot(float setPoint_gyro){
  float kp = 3.5;
  float ki = 0.0;  
  float kd = 0.8;  

//float kp = 0;
//  float ki = 0.0;  
//  float kd = 0.0;

  float final_error_gyro = setPoint_gyro - globalAngle;

  float pTerm = 0;
  float iTerm = 0;
  float dTerm = 0;
  pTerm = kp * final_error_gyro;
  totalError_gyro += final_error_gyro;
  iTerm = ki * totalError_gyro;
  dTerm = kd * (final_error_gyro - prevError_gyro);

  prevError_gyro = final_error_gyro;

  float controlOutput_gyro = pTerm + iTerm + dTerm;

//  Serial.println(controlOutput_gyro);
  return controlOutput_gyro;  
}

float centerBot(float setPoint_us){
  float kp = 2.0;
  float ki = 0.0;  
  float kd = 0.4;  

//float kp = 0.0;
//  float ki = 0.0;  
//  float kd = 0.0;  

  float final_error_us = setPoint_us - (distance2 - distance1);

  float pTerm = 0;
  float iTerm = 0;
  float dTerm = 0;
  pTerm = kp * final_error_us;
  totalError_us += final_error_us;
  iTerm = ki * totalError_us;
  dTerm = kd * (final_error_us - prevError_us);

  prevError_us = final_error_us;
  float controlOutput_us;
  if(ultrasound1OOB == 0 && ultrasound2OOB == 0){
    controlOutput_us = pTerm + iTerm + dTerm;
  }
  else{
    controlOutput_us = 0;
  }

//  Serial.println(controlOutput_us);
  return controlOutput_us;  
}

void allInOne(float setPoint_ultrasound, float setPoint_gyro) {
  float gyro_correction = alignBot(setPoint_gyro);
  float us_correction = centerBot(setPoint_ultrasound);

  float controlOutput = (gyro_correction + us_correction)/2;

  if (controlOutput > 35) {
    controlOutput = 35;
  }
  else if (controlOutput < -35) {
    controlOutput = -35;
  }

  Serial.println(controlOutput);
  turn(95 + controlOutput);
//  Serial.println(controlOutput);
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
//   Serial.print(distance1);
//     Serial.print(",");
//   Serial.println(distance2);
//   Serial.println(" cm");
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
//      Serial.println(setpoint);
  globalAngle = getAngle();
  //  Serial.println(setpoint);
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
