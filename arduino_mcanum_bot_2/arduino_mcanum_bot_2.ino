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
int fast = 100;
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
//    Serial.begin(19200);
//    Serial1.begin(38400);
    Serial1.begin(57600);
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

if (rr1 == 1)
{
       digitalWrite(DIR_PIN, HIGH);
       digitalWrite(DIR_PIN2, HIGH);
      for (int i = 0; i < 10; i++) {
    digitalWrite(STEP_PIN, HIGH);
     digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
//    current_step+=1;
  }
}

if (ll1 == 1)
{
   digitalWrite(DIR_PIN, LOW);
       digitalWrite(DIR_PIN2, LOW);
       for (int i = 0; i <10; i++) {
    digitalWrite(STEP_PIN, HIGH);
    digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
       }
}


   if(currentstateup!=prevstateup && currentstateup==1){
     target_step += 200;
     if(target_step>=1200){
      target_step=1200;
     }
//      digitalWrite(ENABLE_PIN, LOW);
    
   }
   prevstateup=currentstateup;

   
   if(currentstatedown!=prevstatedown && currentstatedown==1){
     target_step -= 200;
     if(target_step<=0){
      target_step=0;
     }
//        digitalWrite(ENABLE_PIN, LOW);
    
   }
   prevstatedown=currentstatedown;
  

       if (current_step < target_step)
    {
       digitalWrite(DIR_PIN, HIGH);
       digitalWrite(DIR_PIN2, HIGH);
//      for (int i = current_step; i < target_step; i++) {
    digitalWrite(STEP_PIN, HIGH);
     digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
//    current_step+=1;
//  }
    }

    else if(current_step > target_step)
    {
       digitalWrite(DIR_PIN, LOW);
       digitalWrite(DIR_PIN2, LOW);
//       for (int i = current_step; i >target_step; i--) {
    digitalWrite(STEP_PIN, HIGH);
    digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
//    current_step-=1;
//  }
    }


   if (cir == 1)
   {
    currentstatecir=1;
   

   }
   else{
    currentstatecir=0;
    
   }
  
   if(tri == 1)
   {
    currentstatetri=1;
    
   }
   else{
     currentstatetri=0;
    
   }
   if(squ == 1)
   {
    currentstatesqu=1;
  
   }
   else{
     currentstatesqu=0;
    
   }

   if(currentstatecir!=prevstatecir && currentstatecir==1){
     turntoflag = false;
     centrerightstart=1;
    turntarget=centreright;
    
   }
   prevstatecir=currentstatecir;

   
   if(currentstatetri!=prevstatetri && currentstatetri==1){
      turntoflag = false;
      centrestart=1;
        turntarget=centre;
   
   }
   prevstatetri=currentstatetri;

   if(currentstatesqu!=prevstatesqu && currentstatesqu==1){
     turntoflag = false;
     centreleftstart=1;
       turntarget=centreleft;
    
   }
   prevstatesqu=currentstatesqu;
//
//if(options == 1)
//   {
//    currentstateoptions=1;
//  
//   }
//   else{
//     currentstateoptions=0;
//    
//   }
////
//   if(currentstateoptions!=prevstateoptions && currentstateoptions==1){
//    
//    
//   }
//    else 
//    {
//      digitalWrite(switchpneumatic,LOW);
//    }
//   }
//   
//   prevstateoptions=currentstateoptions;

gyrodata=yaw-27-9.75;
// 
//  SUM = SUM - READINGS[INDEX];       // Remove the oldest entry from the sum
//  VALUE = gyrodata;        // Read the next sensor value
//  READINGS[INDEX] = VALUE;           // Add the newest reading to the window
//  SUM = SUM + VALUE;                 // Add the newest reading to the sum
//  INDEX = (INDEX+1) % WINDOW_SIZE;   // Increment the index, and wrap to 0 if it exceeds the window size
//
//  AVERAGED = SUM / WINDOW_SIZE;      // Divide the sum of the window by the window size for the result
//
// 
  
//Serial.print("yaw ");
//Serial.println(yaw-27-9.75);
//
//
//Serial.print("turn target  ");
//Serial.println(turntarget);
//Serial.print("gyro data  ");
// 
////  Serial.println(AVERAGED);
//Serial.println(gyrodata);


//
//Serial.print("at target");
if(cro == 1){
//  turntoflag=true;
//  modeteleop = true;
  Serial.println("Exit");
  kill_motor();
}
   
else if(turntoflag == false){
// Serial.print("mode auto");
  turntoflag=turnto(turntarget,gyrodata,2.25,1.4);
}
//else{
  
//  Serial.print("modeteleop");
  teleop(lx,ly,rx);

// leftx = lx;
//  lefty = ly;
//  rightx = rx; 
//
//x=(leftx)/127;
//y=(lefty)/127;
//turn=(rightx)/127;
//power=hypot(x,y);
//theta=atan2(y,x);
//sine=sin(theta- radians(45));
//cose=cos(theta- radians(45));
//maxi=max(abs(sine),abs(cose));
//
//
//leftFront=(power*cose)/maxi +turn;
//rightFront=(power*sine)/maxi -turn;
//leftBack=(power*sine)/maxi +turn;
//rightBack=(power*cose)/maxi -turn;
//
//
//if((power+turn)>1){
//leftFront=leftFront/(power+turn);
//rightFront=rightFront/(power+turn);
//leftBack=leftBack/(power+turn);
//rightBack=rightBack/(power+turn);
//}
//
//if(abs(leftFront)<buff )
//{
//  leftFront = 0;
// }
//else if (leftFront>=buff)
//{
//  set_dirZ(0);
//  leftFront = leftFront*maxpwm;
//  
//}
//else if(leftFront<-buff)
//{
//  set_dirZ(1);
//  Serial.print("leftFront changed direction");
//  leftFront = -leftFront*maxpwm;
//}
////
//if(abs(rightFront)<buff)
//{
//  rightFront = 0;
// }
//else if (rightFront>=buff)
//{
//  set_dirW(1);
//  rightFront = rightFront*maxpwm;
//  
//}
//else if(rightFront<-buff)
//{
//  set_dirW(0);
//  Serial.print("rightFront changed direction");
//  rightFront = -rightFront*maxpwm;
//}
//
//if(abs(leftBack)<buff )
//{
//  leftBack = 0;
// }
//else if (leftBack>=buff)
//{
//  set_dirX(1);
//  leftBack = leftBack*maxpwm;
//  
//}
//else if(leftBack<-buff)
//{
//  set_dirX(0);
//  Serial.print("leftBack changed direction");
//  leftBack = -leftBack*maxpwm;
//}
//
//if(abs(rightBack)<buff)
//{
//  rightBack = 0;
// }
//else if (rightBack>=buff)
//{
//  set_dirY(0);
//  rightBack = rightBack*maxpwm;
//  
//}
//else if(rightBack<-buff)
//{
//  set_dirY(1);
//  Serial.print("rightBack changed direction");
//  rightBack = -rightBack*maxpwm;
//}
//
//Serial.print("theta ");
//Serial.println((int)theta);
//Serial.print("leftFront ");
//Serial.println((int)leftBack);
//Serial.print("rightFront ");
//Serial.println((int)rightBack);
//Serial.print("leftBack ");
//Serial.println((int)leftFront);
//Serial.print("rightBack ");
//Serial.println((int)rightFront);
//  analogWrite(pwm_1,(int)leftBack);
//  analogWrite(pwm_2,(int)rightBack);
//  analogWrite(pwm_3,(int)leftFront);
//  analogWrite(pwm_4,(int)rightFront);
//}

if (rightt == 1)
{
  myservogripper.write(0); 
}
else if (leftt == 1)
{
  myservogripper.write(30);
}

if (upp == 1)
{
  myservoleft.write(95);      
   myservoright.write(85);
}
else if (downn == 1)
{
    myservoleft.write(173);      
   myservoright.write(7);
}

if (options == 1)
{
  digitalWrite(switchpneumatic,HIGH);
}
else if (share == 1)
{
    digitalWrite(switchpneumatic,LOW);
}
//turnto(25,gyrodata,0.01,1);

//}
}
