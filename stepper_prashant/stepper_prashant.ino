int steppin(13);
int dirpin(22);

void setup() {
  // put your setup code here, to run once:
pinMode(steppin,OUTPUT);
pinMode(dirpin,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
digitalWrite(dirpin,HIGH);
for(int x=0;x<=200;x++){
  digitalWrite(steppin,HIGH);
  delayMicroseconds(500);
  digitalWrite(steppin,LOW);
  delayMicroseconds(500);
  }
 //  delay(100);

// digitalWrite(dirpin,LOW);
//for(int y=0;y<=200;y++){
//  digitalWrite(steppin,HIGH);
//  delayMicroseconds(50);
//  digitalWrite(steppin,LOW);
//  delayMicroseconds(500);
//  } 
//  delay(10);
}
