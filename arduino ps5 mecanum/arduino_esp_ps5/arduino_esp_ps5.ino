/*------------------------------------------------------------------------------*/
char c;
int indexA,indexB,indexC,indexD,indexE,indexF,indexG,indexH,indexI,indexJ,indexK,indexL,indexM,indexN,indexO,indexP,indexQ;
String data1,data2,data3,data4,data5,data6,data7,data8,data9,data10,data11,data12,data13,data14,data15,data16,data17;
double leftx=0,lefty=0,rightx=0;//x->0-256,y->0-255
double x=0,y=0,turn=0,power=0,theta=0,leftFront=0,rightFront=0,leftBack=0,rightBack=0,sine=0,cose=0,maxi=0;


int lx,ly,rx,ry,cro,squ,tri,cir,upp,downn,leftt,rightt,ll1,ll2,rr1,rr2,start;

int upc=0, gripc=0, lc=0, rc=0;
int speedm = 25;
int speed_fast =0;
int speed_slow =0;
int fast = 100;
int slow = 80;
int bufpos=60;
int bufneg=-60;
int buff1=50;
int buff2=-50;
double buff=0.196;
int maxpwm = 127;
String datain ;
/*--------------------------variable declaration--------------------------------*/
#define dir_1 27
#define pwm_1 10
#define dir_2 37
#define pwm_2 9
#define dir_3 33
#define pwm_3 7
#define dir_4 31
#define pwm_4 8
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
    Serial.begin(115200);
    Serial2.begin(57600);
//    leftx=97;
//    lefty=97;
//    rightx=0;
}
/*------------------------------------------------------------------------------*/

void loop() {
  fetch_data();
  parse_data(datain);
  leftx = lx;
  lefty = ly;
  rightx = rx; 
//  ps_print();
//  manualNavigationDecision();
  x=(leftx)/127;
y=(lefty)/127;
turn=(rightx)/127;
power=hypot(x,y);
theta=atan2(y,x);
sine=sin(theta- radians(45));
cose=cos(theta- radians(45));
maxi=max(abs(sine),abs(cose));


leftFront=(power*cose)/maxi +turn;
rightFront=(power*sine)/maxi -turn;
leftBack=(power*sine)/maxi +turn;
rightBack=(power*cose)/maxi -turn;


if((power+turn)>1){
leftFront=leftFront/(power+turn);
rightFront=rightFront/(power+turn);
leftBack=leftBack/(power+turn);
rightBack=rightBack/(power+turn);
}


if(abs(leftFront)<buff )
{
  leftFront = 0;
 }
else if (leftFront>=0)
{
  set_dirZ(1);
  leftFront = leftFront*maxpwm;
  
}
else if(leftFront<0)
{
  set_dirZ(0);
  Serial.print("leftFront changed direction");
  leftFront = -leftFront*maxpwm;
}

if(abs(rightFront)<buff)
{
  rightFront = 0;
 }
else if (rightFront>=0)
{
  set_dirW(0);
  rightFront = rightFront*maxpwm;
  
}
else if(rightFront<0)
{
  set_dirW(1);
  Serial.print("rightFront changed direction");
  rightFront = -rightFront*maxpwm;
}

if(abs(leftBack)<buff )
{
  leftBack = 0;
 }
else if (leftBack>=0)
{
  set_dirX(1);
  leftBack = leftBack*maxpwm;
  
}
else if(leftBack<0)
{
  set_dirX(0);
  Serial.print("leftBack changed direction");
  leftBack = -leftBack*maxpwm;
}

if(abs(rightBack)<buff)
{
  rightBack = 0;
 }
else if (rightBack>=0)
{
  set_dirY(0);
  rightBack = rightBack*maxpwm;
  
}
else if(rightBack<0)
{
  set_dirY(1);
  Serial.print("rightBack changed direction");
  rightBack = -rightBack*maxpwm;
}

 

Serial.print("leftFront ");
Serial.println((int)leftBack);
Serial.print("rightFront ");
Serial.println((int)rightBack);
Serial.print("leftBack ");
Serial.println((int)leftFront);
Serial.print("rightBack ");
Serial.println((int)rightFront);
  analogWrite(pwm_1,(int)leftBack);
  analogWrite(pwm_2,(int)rightBack);
  analogWrite(pwm_3,(int)leftFront);
  analogWrite(pwm_4,(int)rightFront);
  
   
}
