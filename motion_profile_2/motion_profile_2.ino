
// Motor connections
#define MOTOR_PIN_PWM 9
#define MOTOR_PIN_DIR 10

// Encoder connections
#define ENCODER_PIN_A 2
#define ENCODER_PIN_B 3

// S-curve motion profile parameters
const double MAX_VELOCITY = 100.0;    // Maximum velocity in encoder ticks per second
const double MAX_ACCELERATION = 50.0; // Maximum acceleration in encoder ticks per second squared
const double TARGET_POSITION = 500.0; // Target position in encoder ticks


volatile long encoderPosition = 0;

void setup() {
  // Set up serial communication
  Serial.begin(9600);

  // Set motor pins as output
  pinMode(MOTOR_PIN_PWM, OUTPUT);
  pinMode(MOTOR_PIN_DIR, OUTPUT);

  // Attach interrupt for encoder
    attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_B),doB,CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_A),doA,CHANGE);

  // Move the motor with S-curve motion profile
  double startVelocity = 0.0;
  double currentVelocity = 0.0;
  double currentPosition = encoderPosition;
  double currentTime = 0.0;

//  Serial.println(encoderPosition);

//  while (currentVelocity < MAX_VELOCITY) {
//    currentVelocity += MAX_ACCELERATION * currentTime;
//    currentPosition += currentVelocity * currentTime;
//    currentTime += 0.001; // Time step (adjust as needed)
//
//    motorControl(currentVelocity);
//  }
//
//  while (currentPosition < TARGET_POSITION) {
//    currentPosition += currentVelocity * currentTime;
//
//    motorControl(currentVelocity);
//  }
//
//  // Stop the motor
//  analogWrite(MOTOR_PIN_PWM, 0);
}

void loop() {
  // Stay here or perform other tasks
  Serial.println(encoderPosition);
}



void motorControl(double speed) {
  speed = constrain(speed, -MAX_VELOCITY, MAX_VELOCITY);
  
  analogWrite(MOTOR_PIN_PWM, abs(speed));
  digitalWrite(MOTOR_PIN_DIR, speed < 0 ? HIGH : LOW);
}

void doA()
{
  if (digitalRead(ENCODER_PIN_A)!=digitalRead(ENCODER_PIN_B))
  {
   encoderPosition++;
  }
  else
  {
    encoderPosition--;
  }
}
void doB()
{
  if (digitalRead(ENCODER_PIN_A)==digitalRead(ENCODER_PIN_B))
  {
    encoderPosition++;
  }
  else
  {
    encoderPosition--;
  }
}
