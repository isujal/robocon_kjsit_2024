#define stepPin1 44
#define dirPin1 51
#define enPin 49

int steps = 1;
//const int enPin = 8;

void setup() {
  pinMode(stepPin1,OUTPUT); 
  pinMode(dirPin1,OUTPUT);
  pinMode(enPin,OUTPUT);
  digitalWrite(enPin,LOW);
  digitalWrite(stepPin1,LOW);
  digitalWrite(dirPin1,LOW);
  
}

void loop() {
  digitalWrite(dirPin1,HIGH); // Enables the motor to move in a particular direction
 
    digitalWrite(stepPin1,HIGH); 
    delayMicroseconds(170); 
    digitalWrite(stepPin1,LOW); 
    delayMicroseconds(170); 

  delay(20); // One second delay
//  digitalWrite(dirPin1,LOW); //Changes the direction of rotation
//  for(int x = 0; x < steps; x++) {
//    digitalWrite(stepPin1,HIGH);
//    delayMicroseconds(500);
//    digitalWrite(stepPin1,LOW);
//    delayMicroseconds(500);
//  }
//  delay(2000); 
}
