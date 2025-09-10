int trigpin=8;
int echopin=9;
int dist;
int Time;

void setup() {
  // put your setup code here, to run once:
pinMode(trigpin,OUTPUT);
pinMode(echopin,INPUT);
Serial.begin(9600);
 
}

void loop() {
  // put your main code here, to run repeatedly:
digitalWrite(trigpin,LOW);
delayMicroseconds(5);
digitalWrite(trigpin,HIGH);
delayMicroseconds(5);
digitalWrite(trigpin,LOW);

Time=pulseIn(echopin,HIGH);
dist=Time*0.034/2;

Serial.print("dist: ");
Serial.println(dist);
}
