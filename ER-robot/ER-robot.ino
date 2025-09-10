
#include <Base_chasis.h>
#include <Servo.h>


/*-----Limit Switches and control parameters-----------*/


#define limitpin 34
#define limitpinintakedown A7
#define limitpinintakeup A8


/*-----distance sensors-----------*/


/*-----trigger states-----------*/
int currentstaterr2=0,prevstaterr2=0,currentstatell2=0,prevstatell2=0;
int currentstatecir=0,prevstatecir=0,currentstatetri=0,prevstatetri=0,currentstatesqu=0,prevstatesqu=0;
int currentstateupp=0,prevstateupp=0,currentstateleftt=0,prevstateleftt=0,currentstaterightt=0,prevstaterightt=0;
int centreforward=220,centrebackward=255,rightforward=180,rightbackward=200,leftforward=150,leftbackward=180,forward=200,backward=255;
double centre=5.71,centreright=24.44,centreleft=-18.43;//angles
int centreleftstart=0,centrestart=0,centrerightstart=0;

/*-----kickpid-----------*/
 //This variable will increase or decrease depending on the rotation of encoder

int retractionspeedkick=30;
//Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
boolean retractionflagkick=true,startshoot=false;
int speed_elsekick = 200;

  int pwmValkick;
  int pidtargetkick=0;
int target1kick=800; // 220
int target2kick=0;
int errorkick,currTkick,prevTkick;
int errorprevkick,dedtkick;
long int poskick=0;

int outputkick,errorintkick,nkick,ukick;
float kpkick = 0.09;//0.1  
float kdkick = 0;//0.125
float kikick =  0;
//
//int buzzer = 40;

/*-----hingepid-----------*/
int retractionspeedhinge=30,forwardspeed=140,starthinge=0;
//Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
boolean retractionflaghinge = true;
int speed_elsehinge = 100;

  int pwmValhinge;
  int pidtargethinge=0;
int target1hinge=450; // 220
int target2hinge=0;
int errorhinge,currThinge,prevThinge;
int errorprevhinge,dedthinge;
long int poshinge=0;

int outputhinge,errorinthinge,nhinge,uhinge;
float kphinge = 0;//0.001
float kdhinge = 0;//0.1
float kihinge =  0;

//int buzzer = 40;
/*----------------------servos--------------------------*/
Servo myservoplatform; 
Servo myservoangle;


/*----------------------Interrupts--------------------------*/
volatile  int temp, countshinge = 0,countskick=0;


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
Base_chasis leftFront(35,HIGH,6,1,HIGH,LOW);
Base_chasis leftBack(29,HIGH,5,2,HIGH,LOW);
Base_chasis rightFront(37,HIGH,9,3,HIGH,LOW);
Base_chasis rightBack(27,HIGH,10,4,HIGH,LOW);

int speed_fast =0,speed_slow=0;
int fast = 150,rotate_fast=100;

/*---------------------Hinge motor--------------------------*/
Base_chasis lefthinge(31,HIGH,8,5,HIGH,LOW);
Base_chasis righthinge(39,HIGH,4,6,HIGH,LOW);



/*---------------------kick motor--------------------------*/
Base_chasis kickmotor(33,HIGH,7,7,HIGH,LOW);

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
  Serial2.begin(38400);

  pinMode(2,INPUT_PULLUP);
  pinMode(3,INPUT_PULLUP);
    pinMode(limitpin,INPUT_PULLUP);
      pinMode(limitpinintakeup,INPUT_PULLUP);
        pinMode(limitpinintakedown,INPUT_PULLUP);

     myservoplatform.attach(11); 
  myservoangle.attach(12);


//  myservoplatform.write(180);      
//   myservoangle.write(0);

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
  attachInterrupt(0, ai0, CHANGE);
   
  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
  attachInterrupt(1, ai1, CHANGE);

  pinMode(5,INPUT_PULLUP);
  pinMode(6,INPUT_PULLUP);
//  attachInterrupt(digitalPinToInterrupt(5), aii0, CHANGE);
//   
//  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
//  attachInterrupt(digitalPinToInterrupt(6), aii1, CHANGE);


    leftFront.killMotor();
     leftBack.killMotor();
    rightFront.killMotor();
    rightBack.killMotor();
     lefthinge.killMotor();
  righthinge.killMotor();
  kickmotor.killMotor();

  Serial.println("stopMotors");

 
 leftFront.begin(true,maxspeed);
 leftBack.begin(true,maxspeed);
 rightFront.begin(true,maxspeed);
 rightBack.begin(true,maxspeed);
lefthinge.begin(true,maxspeed);
righthinge.begin(true,maxspeed);
kickmotor.begin(true,maxspeed);



}

void loop() {
  

 
  
  fetch_data();
  parse_data(datain); 
  manualNavigationDecision();
  grip();

  hinge_launch();
  int errhinge=hinge_pid2();

  kick_launch();
  int errkick=kick_pid2();

//  Serial.print("countskick  ");
//  Serial.print(countskick);
////  
//  Serial.print("  ");
//
//   Serial.print("countshinge  ");
//  Serial.print(countshinge);
////  
//  Serial.print("  ");
//   Serial.print("retractionflagkick  ");
//  Serial.print(retractionflagkick);
//    Serial.print("  ");
//     
   Serial.print("retractionflaghinge  ");
  Serial.print(retractionflaghinge);
   Serial.println("  ");
//     Serial.print("limitswitchintakedown");
//  Serial.println(digitalRead(limitpinintakedown));
//  Serial.print("  ");
//     Serial.print("limitswitchintakeup ");
//  Serial.println(digitalRead(limitpinintakeup));
//       Serial.print("error kick ");
//  Serial.print(errkick);
//    Serial.println("  ");
//
//  Serial.print("limitswitch  ");
//  Serial.println(digitalRead(limitpin));
// ps_print();


   datain="";

 
  
  



}
