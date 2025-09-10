int x=0,y=0;
String datainxy;
int indexX,indexY;
String datax,datay;
#include <SoftwareSerial.h>
SoftwareSerial mySerial(3,4);
void setup() {
  // put your setup code here, to run once:
 mySerial.begin(57600);
 Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  fetch_dataxy();
  parse_dataxy(datainxy);
  Serial.print(x);
  Serial.print(" ");
  Serial.println(y);
  
datainxy ="";
}
