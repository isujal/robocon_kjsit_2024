
#include <Base_chasis.h>
#include <Servo.h>


/*-----Limit Switches and control parameters-----------*/


#define limitpin 34


/*-----distance sensors-----------*/


/*-----trigger states-----------*/
int currentstaterr2=0,prevstaterr2=0,currentstatell2=0,prevstatell2=0;
int currentstatecir=0,prevstatecir=0,currentstatetri=0,prevstatetri=0,currentstatesqu=0,prevstatesqu=0;

double centre=5.71,centreright=24.44,centreleft=-18.43;//angles
int centreleftstart=0,centrestart=0,centrerightstart=0;

/*-----catapult-----------*/
 //This variable will increase or decrease depending on the rotation of encoder
  #define dir_1 39
#define pwm_1 4
int retractionspeed=30;
//Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
boolean retractionflag = true;
int speed_else = 200,speed_centre=200,speed_left=150,speed_right=180;

  int pwmVal;
  int pidtarget=0;
int target1=250; // 220
int target2=20;
int error,currT,prevT;
int errorprev,dedt;
long int pos=0;

int output,errorint,n,u;
float kp = 0.001;//0.001
float kd = 0.1;//0.1
float ki =  0;

int buzzer = 40;
/*----------------------servos--------------------------*/
Servo myservoleft; 
Servo myservoright;
Servo myservogripper;

/*----------------------Interrupts--------------------------*/
volatile int temp, countscatapult = 0;


/*----------------------Stepper motor--------------------------*/
int target_step = 0;
int current_step = 0;
#define STEP_PIN 45
#define DIR_PIN 47
#define ENABLE_PIN 43

#define STEP_PIN2 44
#define DIR_PIN2 51
#define ENABLE_PIN2 49

/*----------------------Pneumatic--------------------------*/
int switchpneumatic = 48;
/*---------------------Base motor--------------------------*/

const int maxspeed=255;
Base_chasis leftFront(27,HIGH,10,1,HIGH,LOW);
Base_chasis leftBack(31,HIGH,8,2,HIGH,LOW);
Base_chasis rightFront(37,HIGH,9,3,HIGH,LOW);
Base_chasis rightBack(33,HIGH,7,4,HIGH,LOW);

int speed_fast =0,speed_slow=0;
int fast = 150,rotate_fast=100;

/*----------------------Data parsing--------------------------*/
char c;

int indexA,indexB,indexC,indexD,indexE,indexF,indexG,indexH,indexI,indexJ,indexK,indexL,indexM,indexN,indexO,indexP,indexQ,indexR,indexS;
String data1,data2,data3,data4,data5,data6,data7,data8,data9,data10,data11,data12,data13,data14,data15,data16,data17,data18,data19;
int lx,ly,rx,ry,cro,squ,tri,cir,upp,downn,leftt,rightt,ll1,ll2,rr1,rr2,start,options,share;
 String datain ;






/*----------------------Timing operations--------------------------*/
int bufpos=40;
int bufneg=-40;
int buff1=40;
int buff2=-40;
//unsigned long timer=millis();
static uint32_t timer1=0,timer2=2,timer3=3;

unsigned long currentMicros;
int interval1=235;
int interval2=235;

/*------------------------------------------------*/



void setup() {

  Serial.begin(19200);
//  Serial2.begin(38400);

  pinMode(2,INPUT_PULLUP);
  pinMode(3,INPUT_PULLUP);
    pinMode(limitpin,INPUT_PULLUP);

//     myservoleft.attach(12); 
//  myservoright.attach(11);
  myservogripper.attach(21); 

//  myservoleft.write(173);      
//   myservoright.write(7);
  myservogripper.write(0); 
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

  //A rising pulse from encodenren activated ai0(). AttachInterrupt 0 is DigitalPin nr 2 on moust Arduino.
  attachInterrupt(0, ai0, RISING);
   
  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
  attachInterrupt(1, ai1, RISING);

    leftFront.killMotor();
     leftBack.killMotor();
    rightFront.killMotor();
    rightBack.killMotor();

  Serial.println("stopMotors");

 
 leftFront.begin(true,maxspeed);
 leftBack.begin(true,maxspeed);
 rightFront.begin(true,maxspeed);
 rightBack.begin(true,maxspeed);



}

void loop() {
  
 
  
  fetch_data();
  parse_data(datain); 
  manualNavigationDecision();
  rackandpinion();
  grip();
  pneumatic();
  catapult_launch();
  int err=catapult_pid();
  shoot_power();



 
  Serial.print("countscatapult  ");
  Serial.print(countscatapult);
  
  Serial.print("  ");
   Serial.print("retractionflag  ");
  Serial.print(retractionflag);
    Serial.print("  ");
       Serial.print("error  ");
//  Serial.print(err);
//    Serial.print("  ");

  Serial.print("limitswitch  ");
  Serial.println(digitalRead(limitpin));
//  ps_print();
   datain="";

 
  
  



}
