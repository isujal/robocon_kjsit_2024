//#include <ArduinoJoystickLibrary.h>

const int motor1PWM = 9;
const int motor1DIR1 = 10;
const int motor1DIR2 = 11;

const int motor2PWM = 6;
const int motor2DIR1 = 7;
const int motor2DIR2 = 8;

const int motor3PWM = 3;
const int motor3DIR1 = 4;
const int motor3DIR2 = 5;

const int motor4PWM = 2;
const int motor4DIR1 = 12;
const int motor4DIR2 = 13;

//Joystick_ joystick;
void setup() {

  pinMode(motor1PWM, OUTPUT);
  pinMode(motor1DIR1, OUTPUT);
  pinMode(motor1DIR2, OUTPUT);

  pinMode(motor2PWM, OUTPUT);
  pinMode(motor2DIR1, OUTPUT);
  pinMode(motor2DIR2, OUTPUT);

  pinMode(motor3PWM, OUTPUT);
  pinMode(motor3DIR1, OUTPUT);
  pinMode(motor3DIR2, OUTPUT);

  pinMode(motor4PWM, OUTPUT);
  pinMode(motor4DIR1, OUTPUT);
  pinMode(motor4DIR2, OUTPUT);
//   joystick.begin();
}

void setup(float vx, float vy, float omega) {
     Serial.begin(115200);
    Serial2.begin(57600);
  // Calculate the individual motor speeds based on the desired velocities (vx, vy, and omega)
  float motor1Speed = vy - vx - omega;
  float motor2Speed = vy + vx + omega;
  float motor3Speed = vy + vx - omega;
  float motor4Speed = vy - vx + omega;

  // Normalize the motor speeds to stay within the -255 to 255 range (assuming PWM range is 0-255)
  // float maxMotorSpeed = max(max(abs(motor1Speed), abs(motor2Speed)), max(abs(motor3Speed), abs(motor4Speed)));
  // if (maxMotorSpeed > 255) {
  //   motor1Speed = motor1Speed / maxMotorSpeed * 255;
  //   motor2Speed = motor2Speed / maxMotorSpeed * 255;
  //   motor3Speed = motor3Speed / maxMotorSpeed * 255;
  //   motor4Speed = motor4Speed / maxMotorSpeed * 255;
  // }

 
}

void loop() {
  // Read joystick values
  int xSpeed = joystick.getAxis(JOY_LX);
  int ySpeed = joystick.getAxis(JOY_RY);
  int rotationSpeed = joystick.getAxis(JOY_LX);


  analogWrite(motor1_A, abs(motor1_Speed));
  analogWrite(motor1_B, 0);
  analogWrite(motor2_A, abs(motor2_Speed)); 
  analogWrite(motor2_B, 0);
  analogWrite(motor3_A, abs(motor3_Speed));
  analogWrite(motor3_B, 0);
  analogWrite(motor4_A, abs(motor4_Speed));
  analogWrite(motor4_B, 0);

  // Set motor directions (adjust HIGH/LOW based on your wiring)
  digitalWrite(motor1_B, motor1_Speed < 0 ? HIGH : LOW);
  digitalWrite(motor2_B, motor2_Speed < 0 ? HIGH : LOW);
  digitalWrite(motor3_B, motor3_Speed < 0 ? HIGH : LOW);
  digitalWrite(motor4_B, motor4_Speed < 0 ? HIGH : LOW);

  delay(100);  // Add a small delay
}
