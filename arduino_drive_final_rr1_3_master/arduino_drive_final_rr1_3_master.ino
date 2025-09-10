int x,y;
String datainxy;
int indexX,indexY;
String datax,datay;
const int dirPin = 5;
const int stepPin = 6;
const int stepsPerRevolution = 200;
#include <SoftwareSerial.h>
SoftwareSerial mySerial(3,4);
void setup() {
  // put your setup code here, to run once:
 mySerial.begin(57600);
 Serial.begin(4800);
   pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  fetch_dataxy();
  parse_dataxy(datainxy);
  Serial.print(x);
  Serial.print(" ");
  Serial.println(y);
  if (x == 1)
  {
    digitalWrite(dirPin, HIGH);
// for(int x = 0; x < stepsPerRevolution; x++)
//  {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(1000);
//  }
  }
    else if (y == 1)
  {
    digitalWrite(dirPin, LOW);
// for(int x = 0; x < stepsPerRevolution; x++)
//  {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(1000);
//  }
  }
  
datainxy ="";
}
