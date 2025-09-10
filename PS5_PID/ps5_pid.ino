/*------------------------------------------------------------------------------*/
char c;

int indexA,indexB,indexC,indexD,indexE,indexF,indexG,indexH,indexI,indexJ,indexK,indexL,indexM,indexN,indexO,indexP,indexQ,indexR,indexS;
String data1,data2,data3,data4,data5,data6,data7,data8,data9,data10,data11,data12,data13,data14,data15,data16,data17,data18,data19;
double leftx=0,lefty=0,rightx=0,turntarget=0;//x->0-256,y->0-255
double x=0,y=0,turn=0,power=0,theta=0,leftFront=0,rightFront=0,leftBack=0,rightBack=0,sine=0,cose=0,maxi=0;


int lx,ly,rx,ry,cro,squ,tri,cir,upp,downn,leftt,rightt,ll1,ll2,rr1,rr2,start,options,share;

int lastButtonState = 0;
int mode=0;

int limitpin = 8;

int currentstaterr2=0,prevstaterr2=0,currentstatell2=0,prevstatell2=0;

volatile unsigned int temp, counts = 0; //This variable will increase or decrease depending on the rotation of encoder
  #define dir_1 33
#define pwm_1 7
int speed_else = 180;
  int pwmVal;
  int pidtarget=0;
int target1=250; // 220
int target2=20;
int error,currT,prevT;
int errorprev,dedt;
long int pos=0;
long int countss;
int output,errorint,n,u;
float kp = 0.001;
float kd = 0;
float ki =  0;

int buzzer = 40;

//const int stepPin = 5; 
//const int dirPin = 3;
//int steps = 800; 

int upc=0, gripc=0, lc=0, rc=0;
int speedm = 25;
int speed_fast =0;
int speed_slow =0;
int speedx =127;
int fast = 255;
int slow = 80;
int bufpos=60;
int bufneg=-60;
int buff1=50;
int buff2=-50;
double buff=0.196;
int maxpwm = 255;
String datain;
boolean retractionflag = true;
/*--------------------------variable declaration--------------------------------*/
// right front Y
#define dir_1 33
#define pwm_1 7
// left front X
#define dir_2 27
#define pwm_2 10
// right back Z
#define dir_3 37
#define pwm_3 9
// left back W
#define dir_4 31
#define pwm_4 8
/*------------------------------------------------------------------------------*/
void setup()
{
    Serial.begin(115200);
    Serial2.begin(38400);
    //Ps3.begin("30:c6:f7:23:d3:e6");
    Serial.println("Ready.");
    pinMode(dir_1, OUTPUT);
    pinMode(pwm_1, OUTPUT);
    pinMode(dir_2, OUTPUT);
    pinMode(pwm_2, OUTPUT);
    pinMode(dir_3, OUTPUT);
    pinMode(pwm_3, OUTPUT);
    pinMode(dir_4, OUTPUT);
    pinMode(pwm_4, OUTPUT);
    Serial.begin(115200);
    Serial2.begin(57600);
    pinMode(buzzer,OUTPUT);

    pinMode(2, INPUT_PULLUP); // internal pullup input pin 2 
  
    pinMode(3, INPUT_PULLUP); // internalเป็น pullup input pin 3
//Setting up interrupt
  //A rising pulse from encodenren activated ai0(). AttachInterrupt 0 is DigitalPin nr 2 on moust Arduino.
  attachInterrupt(0, ai0, RISING);
   
  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
  attachInterrupt(1, ai1, RISING);
//    pinMode(stepPin,OUTPUT); 
//    pinMode(dirPin,OUTPUT);
//    leftx=97;
//    lefty=97;
//    rightx=0;
}
/*------------------------------------------------------------------------------*/

void loop() {
     fetch_data();
     parse_data(datain);
//     ps_print();
if(ll2 == 1)
   {
    currentstatell2=1;
    
   }
   else{
     currentstatell2=0;
    
   }
//   if(rr2 == 1)
//   {
//    currentstaterr2=1;
//  
//   }
//   else{
//     currentstaterr2=0;
//    
//   }

   if(currentstatell2!=prevstatell2 && currentstatell2==1){
     retractionflag = false;
    pidtarget=target1;
    
   }
   prevstatell2=currentstatell2;

   
   if(currentstaterr2!=prevstaterr2 && currentstaterr2==1){
      retractionflag = true;
        pidtarget=target2;
   
   }
   prevstaterr2=currentstaterr2;

//    Serial.print("countss = ");
//    Serial.println(counts);
    if(countss >= 120 && retractionflag == false)
    {
      
      error = target1 - countss;
    dedt = (error-errorprev);
    errorint = errorint + error;
    output = kp*error + kd*dedt + ki*errorint;
    output = abs(output);
    if(error >= 0)
    {
      digitalWrite(dir_1, HIGH);
    }
    else
    {
      digitalWrite(dir_1, LOW);
    }
    
//    analogWrite(pwm_1,255);
    if(output>255)
    {
//      n = 255;
      analogWrite(pwm_1,255);
    }
    else if (output>0)
    {
      analogWrite(pwm_1,output);
    }  
    else if (output<=0)
    {
      analogWrite(pwm_1,0) ; 
    }
    Serial.print("ERROR= ");
    Serial.println(error);
    Serial.print("  ");
    errorprev = error;
    }

    else if (retractionflag == true)
    {
//      if (digitalRead(limitpin) == HIGH)
//      {
//        counts = 0;
//        analogWrite(pwm_1,0);
//      }
//      else 
//      {
        target1 = 50;
      digitalWrite(dir_1,LOW);
      analogWrite(pwm_1,50);
//      delay(2000);
//      }
      
    }
    else if (retractionflag==false) 
    {
      digitalWrite(dir_1, HIGH);
      analogWrite(pwm_1,speed_else) ;
    }

//     manualNavigationDecision();
//     if (cro == 1)
//  {
//    pid_catapult();
//  }
//  else if (cir == 1)
//  {
//    reverse_pid_catapult();
//  }
  


}
