//the Wiring:
//Brown: 5V DC
//Blue:  GNG
//Black: Signal, to PIN 2
//
//
//
//
// * 
//
//*/
#define SENSOR 2 // define pint 2 for sensor
#define ACTION 13 // define pin 9 as for ACTION

/*
 * Permission granted to share this code given that this
 * note is kept with the code.
 * Disclaimer: this code is "AS IS" and for educational purpose only.
 * 
 */

void setup() {
  // E18-D80NK Obstacle Sensor Code by Robojax.com 2018022
  Serial.begin(9600);// setup Serial Monitor to display information
  pinMode(SENSOR, INPUT_PULLUP);// define pin as Input  sensor
  pinMode(ACTION, OUTPUT);// define pin as OUTPUT for ACTION
}

void loop() {
  // E18-D80NK Obstacle Sensor Code by Robojax.com 2018022
  int L =digitalRead(SENSOR);// read the sensor 
   Serial.println(L);
      if(L == 0){
    Serial.println(" Obstacle detected");
    digitalWrite(ACTION,HIGH);// send singal
    
     }else{

     Serial.println("  === All clear");
     digitalWrite(ACTION,LOW);// turn the relay OFF
     }
  delay(50);
 // E18-D80NK Obstacle Sensor Code by Robojax.com 2018022
}
