#include <Arduino.h>
#include <stdio.h>
#define ENCA 2 // YELLOW
#define ENCB 3 // WHITE

int motor_dir_pin = 10;
int motor_pwm_pin = 11;

volatile int posi = 0; 
long prevT = 0;
unsigned long int x=0;
 unsigned long countskick = 0;
 unsigned long RPMTimeCheck = 0;
int TimeDifference=0;
unsigned int EncoderTicksPerMotorRev = 2400, input=0;
float rpml=0, r1=0;

int push_pin = 5;
int pushVal = 0;
int currentstatecir = 0;
int prevstatecir = 0;
int currentstatesqu = 0;
int prevstatesqu = 0;

int indexA, indexB, indexC, indexD, indexE, indexF, indexG, indexH, indexI, indexJ, indexK, indexL, indexM, indexN, indexO, indexP, indexQ, indexR, indexS;
String data1, data2, data3, data4, data5, data6, data7, data8, data9, data10, data11, data12, data13, data14, data15, data16, data17, data18, data19;

int lx, ly, rx, ry, cro, squ, tri, cir, upp, downn, leftt, rightt, ll1, ll2, rr1, rr2, start, options, share;

boolean motor_flag = false;
void setup() {
  // put your setup code here, to run once:
  pinMode(9,OUTPUT);              // PWM output control motor.
  pinMode(10,OUTPUT);
  pinMode(11,OUTPUT);

  pinMode(ENCA,INPUT);          //Encoder stuff
  pinMode(ENCB,INPUT);

    attachInterrupt(digitalPinToInterrupt(ENCB),doB,CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCA),doA,CHANGE);
pinMode(push_pin,INPUT);
Serial.begin(115200);
Serial2.begin(38400);
}

void loop() {
  // put your main code here, to run repeatedly:
//pushVal = digitalRead(push_pin);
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
toggle();
Serial.println(motor_flag);
if (motor_flag == true)
{
  digitalWrite(motor_dir_pin,HIGH);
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
            analogWrite(motor_pwm_pin,y);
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
}
else if (motor_flag == false)
{
  digitalWrite(motor_pwm_pin,LOW);
}
}
void toggle()
{
  if (cir == 1)
  {
    currentstatecir = 0;

  }
  else {
    currentstatecir = 1;

  }

  if (currentstatecir != prevstatecir && currentstatecir == 0) {

if (motor_flag == true)
{
  motor_flag = false;
}
else if (motor_flag == false)
{
  motor_flag = true;
}
  }
  prevstatecir = currentstatecir;
}


void fetch_data() {


  if (Serial2.available() > 0) {

    datain = Serial2.readStringUntil('!');
  }

}


void parse_data(String datain)
{

  indexA = datain.indexOf("A");
  indexB = datain.indexOf("B");
  indexC = datain.indexOf("C");
  indexD = datain.indexOf("D");
  indexE = datain.indexOf("E");
  indexF = datain.indexOf("F");
  indexG = datain.indexOf("G");
  indexH = datain.indexOf("H");
  indexI = datain.indexOf("I");
  indexJ = datain.indexOf("J");
  indexK = datain.indexOf("K");
  indexL = datain.indexOf("L");
  indexM = datain.indexOf("M");
  indexN = datain.indexOf("N");
  indexO = datain.indexOf("O");
  indexP = datain.indexOf("P");
  indexQ = datain.indexOf("Q");
  indexR = datain.indexOf("R");
  indexS = datain.indexOf("S");

  data1 = datain.substring(0, indexA);
  data2 = datain.substring(indexA + 1, indexB);
  data3 = datain.substring(indexB + 1, indexC);
  data4 = datain.substring(indexC + 1, indexD);
  data5 = datain.substring(indexD + 1, indexE);
  data6 = datain.substring(indexE + 1, indexF);
  data7 = datain.substring(indexF + 1, indexG);
  data8 = datain.substring(indexG + 1, indexH);
  data9 = datain.substring(indexH + 1, indexI);
  data10 = datain.substring(indexI + 1, indexJ);
  data11 = datain.substring(indexJ + 1, indexK);
  data12 = datain.substring(indexK + 1, indexL);
  data13 = datain.substring(indexL + 1, indexM);
  data14 = datain.substring(indexM + 1, indexN);
  data15 = datain.substring(indexN + 1, indexO);
  data16 = datain.substring(indexO + 1, indexP);
  data17 = datain.substring(indexP + 1, indexQ);
  data18 = datain.substring(indexQ + 1, indexR);
  data19 = datain.substring(indexR + 1, indexS);


  lx = data1.toInt();
  ly = data2.toInt();
  rx = data3.toInt();
  ry = data4.toInt();
  cro = data5.toInt();
  squ = data6.toInt();
  tri = data7.toInt();
  cir = data8.toInt();
  upp = data9.toInt();
  downn = data10.toInt();
  leftt = data11.toInt();
  rightt = data12.toInt();
  ll1 = data13.toInt();
  ll2 = data14.toInt();
  rr1 = data15.toInt();
  rr2 = data16.toInt();
  start = data17.toInt();
  options = data18.toInt();
  share = data19.toInt();


}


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
