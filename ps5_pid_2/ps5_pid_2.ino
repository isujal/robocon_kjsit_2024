 #include <Wire.h>
 #include <Base_chasis.h>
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
#define DIR_PIN2 51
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
const int maxspeed=255;
int delhigh=25,dellow=10;
long currtime=0,prevtime=0;

boolean retractionflag = true;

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
//int pidtarget=0;
  int pwmValkick;
  int pidtargetkick=0;
int target1kick=800; // 220
int target2kick=0;
int errorkick,currTkick,prevTkick;
int errorprevkick,dedtkick;
long int poskick=0;

int outputkick,errorintkick,nkick,ukick;
float kpkick = 0.2;//0.1  
float kdkick = 0;//0.125
float kikick =  0;
//
//int buzzer = 40;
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
float kp = 0;
float kd = 0;
float ki =  0;


/*----------------------Interrupts--------------------------*/
//volatile  int temp, countshinge = 0,countskick=0;


/*---------------------kick motor--------------------------*/
Base_chasis kickmotor(33,HIGH,7,7,HIGH,LOW);


/*--------------------------variable declaration--------------------------------*/

// left back X
// left back x
//#define dir_1 31
//#define pwm_1 8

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
    Serial2.begin(57600);
    myservoleft.attach(12); 
  myservoright.attach(11);
  myservogripper.attach(21); 
   
myservoleft.write(173);      
   myservoright.write(7);
  myservogripper.write(90); 
  
  kickmotor.killMotor();
  
kickmotor.begin(true,maxspeed);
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
//     servo();
 if(ll2 == 1)
   {
    currentstatell2=1;
    
   }
   else{
     currentstatell2=0;
    
   }
   if(rr2 == 1)
   {
    currentstaterr2=1;
  
   }
   else{
     currentstaterr2=0;
    
   }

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
      
      error = pidtarget - countss;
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
//    else if (retractionflag==false) 
//    {
//      digitalWrite(dir_1, HIGH);
//      analogWrite(pwm_1,speed_else) ;
//    }
}
