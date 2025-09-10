 #include<Servo.h>
Servo myServo1;
Servo myServo2;
/*------------------------------------------------------------------------------*/
char c;

int indexA,indexB,indexC,indexD,indexE,indexF,indexG,indexH,indexI,indexJ,indexK,indexL,indexM,indexN,indexO,indexP,indexQ,indexR,indexS;
String data1,data2,data3,data4,data5,data6,data7,data8,data9,data10,data11,data12,data13,data14,data15,data16,data17,data18,data19;
double leftx=0,lefty=0,rightx=0,turntarget=0;//x->0-256,y->0-255
double x=0,y=0,turn=0,power=0,theta=0,leftFront=0,rightFront=0,leftBack=0,rightBack=0,sine=0,cose=0,maxi=0;


int lx,ly,rx,ry,cro,squ,tri,cir,upp,downn,leftt,rightt,ll1,ll2,rr1,rr2,start,options,share;
int servoPin1=7;
int angle1 = 0;
int angle1step = 1;
int servoPin2=8;
int angle2 = 0;
int angle2step = 1;
int upc=0, gripc=0, lc=0, rc=0;
int speedm = 25;
int speed_ =0;
int speed_slow =0;
int speed_fast =255;
int fast = 255;
int slow = 80;
int bufpos=60;
int bufneg=-60;
int buff1=50;
int buff2=-50;
double buff=0.196;
int maxpwm = 127;
int switchpneumatic=52;
String datain ;
/*--------------------------variable declaration--------------------------------*/
// right front Y
#define dir_1 37
#define pwm_1 9
// left front X
#define dir_2 35
#define pwm_2 6
// right back Z
#define dir_3 27
#define pwm_3 10
// left back W
#define dir_4 29
#define pwm_4 5

//#define dir_5 33
//#define pwm_5 7
/*------------------------------------------------------------------------------*/
void setup()
{
    Serial.begin(115200);
    Serial2.begin(57600);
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
//    pinMode(dir_5, OUTPUT);
//    pinMode(pwm_5, OUTPUT);
      myServo1.attach(servoPin1);
//  myServo.write(90);
  pinMode(servoPin1,OUTPUT);
    myServo2.attach(servoPin2);
//  myServo.write(90);
  pinMode(servoPin2,OUTPUT);
}
/*------------------------------------------------------------------------------*/

void loop() {
  fetch_data();
  parse_data(datain); 
//  ps_print();
  manualNavigationDecision();
//    if (cir == 1)
//  {
//    digitalWrite(dir_5,HIGH);
//    analogWrite(pwm_5,144);
////    delay(200);
////    analogWrite(pwm_5,0);
////    delay(10000);
//  }
//    else 
//  {
//    analogWrite(pwm_5,0);
//  }
//
// if (tri == 1)
//  {
//    digitalWrite(dir_5,HIGH);
//    analogWrite(pwm_5,85);
////    delay(200);
////    analogWrite(pwm_5,0);
////    delay(10000);
//    
//  }
//    else
//  {
//    analogWrite(pwm_5,0);
//  }
//
//  if (squ == 1)
//  {
//    digitalWrite(dir_5,HIGH);
//    analogWrite(pwm_5,144);
//    delay(250);
//    analogWrite(pwm_5,0);
//  }
//    else
//  {
//    analogWrite(pwm_5,0);
//  }
//
// if (cro == 1)
//  {
//    digitalWrite(dir_5,HIGH);
//    analogWrite(pwm_5,255);
//  }
//  else
//  {
//   analogWrite(pwm_5,0);
//  }
//
//      if (upp==1)
//   {
//    angle1 = angle1 + angle1step;
//    myServo1.write(angle1);
//    delay(8);
//   }
// else if(downn == 1)
//   {
//    angle1 = angle1 - angle1step;
//    myServo1.write(angle1);
//    delay(8);
//   }
//   if (rightt==1)
//   {
//    angle2 = angle2 + angle2step;
//    myServo2.write(angle2);
//    delay(8);
//   }
// else if(downn == 1)
//   {
//    angle2 = angle2 - angle2step;
//    myServo2.write(angle2);
//    delay(8);
//   }
//   //pneumatic
//
//   if (rr1==1)
//   {
//    digitalWrite(switchpneumatic,HIGH);
//   }
// else if(ll1 == 1)
//   {
//    digitalWrite(switchpneumatic,LOW);
//   }
   
}
