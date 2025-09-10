//S-curve motion profile
#include <Arduino.h>
#include <stdio.h>
#define ENCA 2 // YELLOW
#define ENCB 3 // WHITE 
volatile int posi = 0; 
long prevT = 0;
unsigned long int x=0;
 unsigned long countskick = 0;
 unsigned long RPMTimeCheck = 0;
int TimeDifference=0;
unsigned int EncoderTicksPerMotorRev = 2400, input=0;
float rpml=0, r1=0;
void setup() {
  Serial.begin(9600);             // open the serial port at 9600 bps:
  pinMode(LED_BUILTIN, OUTPUT);   // Onboard LED a cycle blink.
  pinMode(9,OUTPUT);              // PWM output control motor.
  pinMode(10,OUTPUT);
  pinMode(11,OUTPUT);

  pinMode(ENCA,INPUT);          //Encoder stuff
  pinMode(ENCB,INPUT);

    attachInterrupt(digitalPinToInterrupt(ENCB),doB,CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCA),doA,CHANGE);
  
}

void loop() { 
  Serial.print(countskick);
  Serial.print("  ");
  { digitalWrite(9,HIGH);
   digitalWrite(10,LOW);
    
    double mn = 0;   /*  start point seconds. */
    double mx = 5;   /*  time seconds */
    double a1 = 15;      double a2 = 20;              /* accel and decel slope  */
    double c1 = 0.8;    double c2 = 4.2;            /* half point of slope  */
    double y1;          double y2;      double y;
    double temp;                                    /* temp variable for calculation */
    double x[1000], f[1000];                        /* this is static allocation */
    int n = 50;                                   /*  assign No. of point plot. */
    int i;
    int pos = 0; 
      for (i = 0; i < n ; i++)  
      {
        temp = double((mx-mn)/(n));
        f[i] = mn + temp * i;
        {
            y1 = 1/(1 + exp(-a1*(f[i]-c1)));      /* S-curve acceleration */
            y2 = 1/(1 + exp(-a2*(f[i]-c2)));      /* S-curve deceleration */
            y  = abs((y1)- y2)*255;               /* absolute and *255 for scale up to PWM */
            {if (y<1){rpml=0;}
            rpml = (rpml + r1) / 2;
            r1=rpml;
            /*PWM analog output pin 9 from y value 0 - 255 */
            analogWrite(11,y);
            Serial.print(y);//,3);    /* print the number */
            Serial.print(" ");
            Serial.print(rpml);
            Serial.println();    
////////////////////////////////////////////Encoder stuff///////
     if(countskick >=11)
   {//half rev 12
    //rpm = 30*1000/((millis() - timeold)* half_revolutions);
    rpml=(millis() - RPMTimeCheck); //pos=rpml;
    rpml = (countskick/rpml);
    rpml = rpml*1000;
    rpml=rpml/52;
    rpml = rpml*60;
    RPMTimeCheck= millis();
    countskick=0; }
    else {}     //Serial.println(rpml);
      }
    }
  }
} }

void doA()
{
  if (digitalRead(ENCA)!=digitalRead(ENCB))
  {
   countskick++;
  }
  else
  {
    countskick--;
  }
}
void doB()
{
  if (digitalRead(ENCA)==digitalRead(ENCB))
  {
    countskick++;
  }
  else
  {
    countskick--;
  }
}
