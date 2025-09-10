 #include <Wire.h>
 #include <Servo.h>
int centrestate=0,centrerightstate=0,centreleftstate=0;
int proximity_pin = 50;
Servo myservoleft; 
Servo myservoright;
boolean modeteleop=true;
Servo myservogripper;
int switchpneumatic = 48;
float yaw=0,pitch=0,roll=0;
 #define WINDOW_SIZE 20

int INDEX = 0;
int VALUE = 0;
int SUM = 0;
int READINGS[WINDOW_SIZE];
int AVERAGED = 0;
 /*------------------------------------------------------------------------------*/



int indexA,indexB,indexC,indexD,indexE,indexF,indexG,indexH,indexI,indexJ,indexK,indexL,indexM,indexN,indexO,indexP,indexQ,indexR,indexS;
String data1,data2,data3,data4,data5,data6,data7,data8,data9,data10,data11,data12,data13,data14,data15,data16,data17,data18,data19;
double leftx=0,lefty=0,rightx=0,turntarget=0;//x->0-256,y->0-255
double x=0,y=0,turn=0,power=0,theta=0,leftFront=0,rightFront=0,leftBack=0,rightBack=0,sine=0,cose=0,maxi=0;


int lx,ly,rx,ry,cro,squ,tri,cir,upp,downn,leftt,rightt,ll1,ll2,rr1,rr2,start,options,share;

int lastButtonState = 0;
int mode=0,currentstateup=0,prevstateup=0,currentstatedown=0,prevstatedown=0;

int target_step = 0;
int current_step = 0;
#define STEP_PIN 45
#define DIR_PIN 47
#define ENABLE_PIN 43

#define STEP_PIN2 44
#define DIR_PIN2  51
#define ENABLE_PIN2 49

boolean turntoflag = true;
int steps = 800; 
boolean attarget=false;

int upc=0, gripc=0, lc=0, rc=0;
int speedm = 25;
int speed_fast =0;
int speed_slow =0;
int speedx =255;
int fast = 255;
int slow = 80;
int bufpos=60;
int bufneg=-60;
int buff1=50;
int buff2=-50;
int buffturn=0.05;
int turnmaxspeed = 50;
double buff=0.196,gyrodata=0; //wrt 127 joystick mapping
//double buff=0;
int maxpwm = 255;
String datain,datain1;

int delhigh=25,dellow=10;
long currtime=0,prevtime=0;
int currentstatecir=0,prevstatecir=0,currentstatetri=0,prevstatetri=0,currentstatesqu=0,prevstatesqu=0,currentstateoptions=0,prevstateoptions=0;
//long currtime=0,prevtime=0;
double centre=5.71,centreright=24.44,centreleft=-18.43;
int centreleftstart=0,centrestart=0,centrerightstart=0;
/*--------------------------variable declaration--------------------------------*/

// left back X
// left back x
#define dir_1 31
#define pwm_1 8

// right back Y
// right back
#define dir_2 33
#define pwm_2 7

// left front
// left front Z
#define dir_3 27
#define pwm_3 10

// right front W
// right front
#define dir_4 37
#define pwm_4 9

#define dir_belt 22
#define pwm_belt 20


int c = 0;
/*------------------------------------------------------------------------------*/
void setup()
{
  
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
    pinMode(switchpneumatic,OUTPUT);
    Serial.begin(19200);
//    Serial1.begin(38400);
    Serial2.begin(38400);
    myservoleft.attach(12); 
  myservoright.attach(11);
  myservogripper.attach(21); 
   
myservoleft.write(173);      
   myservoright.write(7);
  myservogripper.write(17); 
   pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);

  // Set the initial state of the motor control pins
  digitalWrite(STEP_PIN, LOW);
  digitalWrite(DIR_PIN, LOW);
  digitalWrite(ENABLE_PIN, LOW);

    pinMode(STEP_PIN2, OUTPUT);
  pinMode(DIR_PIN2, OUTPUT);
  pinMode(ENABLE_PIN2, OUTPUT);

  // Set the initial state of the motor control pins
  digitalWrite(STEP_PIN2, LOW);
  digitalWrite(DIR_PIN2, LOW);
  digitalWrite(ENABLE_PIN2, LOW);
//    leftx=30;
//    lefty=120;
//    rightx=0;

}
/*------------------------------------------------------------------------------*/

void loop() {
     fetch_data();
     parse_data(datain);
//     manualNavigationDecision();
//      fetch_data1();
//     parse_data1(datain1);
//ps_print();//dont keep on when working with gyro

stepper();
//if (upp == 1)
//{
//  myservoleft.write(95);      
//   myservoright.write(85);
//}
//else if (downn == 1)
//{
//    myservoleft.write(173);      
//   myservoright.write(7);
//}

}
