#include <Wire.h>
#include <Base_chasis.h>
#include <Servo.h>
#include <ezButton.h>
 #include <FastLED.h>

#define LED_PIN 42     // Pin connected to the data input of the LED strip
#define NUM_LEDS 30        // Number of LEDs in the strip
#define LED_TYPE WS2811   // LED strip type
#define BRIGHTNESS  255
#define COLOR_ORDER GRB
CRGB leds[NUM_LEDS];
//#define limitpin A3
ezButton feedlimitSwitch(A3);
ezButton leftstepperlimit(A0);
ezButton rightstepperlimit(A2);
ezButton downstepperlimit(A4);
//#define kicklimit 20
int centrestate = 0, centrerightstate = 0, centreleftstate = 0;
int proximity_pin = 18;
int state1;
int state2;
int state3;
int state4;
Servo myservoleft;
Servo myservoright;
boolean modeteleop = true;
Servo myservogripper;
int switchpneumatic = 48;
float yaw = 0, pitch = 0, roll = 0;
#define WINDOW_SIZE 20

int INDEX = 0;
int VALUE = 0;
int SUM = 0;
int READINGS[WINDOW_SIZE];
int AVERAGED = 0;
/*------------------------------------------------------------------------------*/



int indexA, indexB, indexC, indexD, indexE, indexF, indexG, indexH, indexI, indexJ, indexK, indexL, indexM, indexN, indexO, indexP, indexQ, indexR, indexS;
String data1, data2, data3, data4, data5, data6, data7, data8, data9, data10, data11, data12, data13, data14, data15, data16, data17, data18, data19;
double leftx = 0, lefty = 0, rightx = 0, turntarget = 0; //x->0-256,y->0-255
double x = 0, y = 0, turn = 0, power = 0, theta = 0, leftFront = 0, rightFront = 0, leftBack = 0, rightBack = 0, sine = 0, cose = 0, maxi = 0;


int lx, ly, rx, ry, cro, squ, tri, cir, upp, downn, leftt, rightt, ll1, ll2, rr1, rr2, start, options, share;

int lastButtonState = 0;
int mode = 0, currentstateup = 0, prevstateup = 0, currentstatedown = 0, prevstatedown = 0;

int target_step = 0;
int current_step = 0;
boolean  stepperholdflag = false;
boolean stepperupflag = false;
boolean stepperdownflag = false;

boolean feedshootflag = false;
boolean feedretractflag = true;

//const int enPin = 21;
//const int stepPin1 = 4;
//const int dirPin1 = 20;

#define STEP_PIN 45
#define DIR_PIN 47
#define ENABLE_PIN 43

#define STEP_PIN2 44
#define DIR_PIN2  51
#define ENABLE_PIN2 49

boolean turntoflag = true;
int steps = 400;
int steps2 = 180 ;
int step_delay2 = 7;
int step_delay = 500;
boolean attarget = false;

int upc = 0, gripc = 0, lc = 0, rc = 0;
int speedm = 25;
int feed_speed = 162;
int speed_fast = 0;
int speed_slow = 0;
int speedx = 255;
int fast = 255;
int slow = 200;
int slow2 = 100;
int bufpos = 60;
int bufneg = -60;
int buff1 = 50;
int buff2 = -50;
int buffturn = 0.05;
int turnmaxspeed = 50;
double buff = 0.196, gyrodata = 0; //wrt 127 joystick mapping
//double buff=0;
int maxpwm = 255;
String datain, datain1;
const int maxspeed = 255;
int delhigh = 25, dellow = 10;
long currtime = 0, prevtime = 0;


/*-----trigger states-----------*/
int currentstaterr2 = 0, prevstaterr2 = 0, currentstatell2 = 0, prevstatell2 = 0, currentstatedownn = 0, prevstatedownn = 0;
int currentstaterr1 = 0, prevstaterr1 = 0, currentstatell1 = 0, prevstatell1 = 0;
int currentstatecir = 0, prevstatecir = 0, currentstatetri = 0, prevstatetri = 0, currentstatesqu = 0, prevstatesqu = 0, currentstatecro = 0, prevstatecro = 0;
int currentstateupp = 0, prevstateupp = 0, currentstateleftt = 0, prevstateleftt = 0, currentstaterightt = 0, prevstaterightt = 0;
//int centreforward=230,centrebackward=255,rightforward=150,rightbackward=180,leftforward=180,leftbackward=200,forward=0,backward=0;
int centreforward = 125, centrebackward = 145, rightforward = 135, rightbackward = 155, leftforward = 110, leftbackward = 140, downforward = 60, downbackward = 80, forward = 0,backward = 0;
double centre = 5.71, centreright = 24.44, centreleft = -18.43; //angles
int centreleftstart = 0, centrestart = 0, centrerightstart = 0;



/*-----kickpid-----------*/
//This variable will increase or decrease depending on the rotation of encoder

//int retractionspeedkick = 30;
//Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
boolean pidtargetflagkick = false, startshoot = false;
int speed_elsekick = 0;
int output_max_speed = 0;
int setpointkick = 0;
int pwmValkick;
int pidtargetkick = 0;
int target1kick = 900; // 220
int target2kick = 0;
int setpointshootkick = 450;
int setpointretractkick = 250;
int errorkick,currTkick, prevTkick;
int errorprevkick, dedtkick;
long int poskick = 0;
int delay1 = 0;
int delay2 = 0;

int outputkick, errorintkick, nkick, ukick;
float kpkick = 0.001;//0.1
float kdkick = 0;//0.125
float kikick =  0;

//int buzzer = 40;



/*-----kickpidretfact-----------*/
//This variable will increase or decrease depending on the rotation of encoder

int retractionspeedkick = 30;
//Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
boolean retractionflagkick = false;
boolean pidretractionflagkick = false, startretract = false;
int errorretractkick, currTretractkick, prevTretractkick;
int errorprevretractkick, dedtretractkick;

int outputretractkick, errorintretractkick;
float kpretractkick = 0.01;//0.1
float kdretractkick = 0;//0.125
float kiretractkick =  0;
//
//int buzzer = 40;


/*----------------------Interrupts--------------------------*/
volatile  int temp, countshinge = 0, countskick = 0;


/*---------------------kick motor--------------------------*/
Base_chasis kickmotor(31, HIGH, 8, 7, HIGH, LOW);

/*--------------------------variable declaration--------------------------------*/

// left back X
// left back x
#define dir_1 37
#define pwm_1 9

// right back Y
// right back
#define dir_2 29
#define pwm_2 5


// left front
// left front Z
#define dir_3 27
#define pwm_3 10

// right front W
// right front
#define dir_4 35
#define pwm_4 6

#define dir_feed 39
#define pwm_feed 4

//#define dir_kick 29
//#define pwm_kick 5





int c = 0;
/*------------------------------------------------------------------------------*/
void setup()
{
   FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection( TypicalLEDStrip );
    FastLED.setBrightness(  BRIGHTNESS );// Turn off all LEDs
  feedlimitSwitch.setDebounceTime(50);
  leftstepperlimit.setDebounceTime(50);
  rightstepperlimit.setDebounceTime(50);
  downstepperlimit.setDebounceTime(50);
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
  pinMode(dir_feed, OUTPUT);
  pinMode(pwm_feed, OUTPUT);
  pinMode(proximity_pin, INPUT);
  //    pinMode(limitpin,INPUT);
  //    pinMode(kicklimit,INPUT_PULLUP);
  //    while()
  //    {
  //
  //    }
  //    pinMode(dir_kick, OUTPUT);
  //    pinMode(pwm_kick, OUTPUT);
  pinMode(switchpneumatic, OUTPUT);
  Serial.begin(19200);
  //    Serial1.begin(38400);
  Serial2.begin(38400);
  //    myservoleft.attach(12);
  myservoright.attach(11);
  myservogripper.attach(12);

  myservoleft.write(173);
  myservoright.write(7);
  myservogripper.write(130);
  kickmotor.killMotor();

  kickmotor.begin(true, maxspeed);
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

//  pinMode(stepPin1, OUTPUT);
//  pinMode(dirPin1, OUTPUT);
//  pinMode(enPin, OUTPUT);
//  digitalWrite(enPin, LOW);
//  digitalWrite(stepPin1, LOW);
//  digitalWrite(dirPin1, LOW);

  pinMode(2, INPUT_PULLUP); // internal pullup input pin 2

  pinMode(3, INPUT_PULLUP); // internalเป็น pullup input pin 3
  //Setting up interrupt
  //A rising pulse from encodenren activated ai0(). AttachInterrupt 0 is DigitalPin nr 2 on moust Arduino.
  attachInterrupt(0, ai0, RISING);

  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
  attachInterrupt(1, ai1, RISING);
  //    leftx=30;
  //    lefty=120;
  //    rightx=0;

  //while(leftstepperlimit.getState()==HIGH || rightstepperlimit.getState()==HIGH){
  //  if(leftstepperlimit.getState()==HIGH){
  //    digitalWrite(DIR_PIN, LOW);
  //
  //    digitalWrite(STEP_PIN, HIGH);
  //
  //    delayMicroseconds(step_delay);
  //    digitalWrite(STEP_PIN, LOW);
  //
  //    delayMicroseconds(step_delay);
  //  }
  //  if(rightstepperlimit.getState()==HIGH){
  //    digitalWrite(DIR_PIN2, LOW);
  //
  //    digitalWrite(STEP_PIN2, HIGH);
  //
  //    delayMicroseconds(step_delay);
  //    digitalWrite(STEP_PIN2, LOW);
  //
  //    delayMicroseconds(step_delay);
  //
  //  }
  //
  //}

}
/*------------------------------------------------------------------------------*/

void loop() {
  FastLED.show();
    feedlimitSwitch.loop();
    leftstepperlimit.loop();
    rightstepperlimit.loop();
    downstepperlimit.loop();
  //    state = digitalRead(limitpin);
  // Serial.println(state);
  //
  //
  state1 = feedlimitSwitch.getState();
  state2 = leftstepperlimit.getState();
  state3 = rightstepperlimit.getState();
state4 = downstepperlimit.getState();

//  Serial.print(output_max_speed);
//Serial.print("  ");
  Serial.print(stepperupflag);
  Serial.print("  ");


     Serial.print(stepperdownflag);
  Serial.print("  ");
  Serial.print(stepperholdflag);
  Serial.println("  ");
//Serial.print(feedretractflag);
//Serial.print("  ");
//        Serial.print(retractionflagkick);
//        Serial.print("  ");
//        Serial.print(startshoot);
//        Serial.print("  ");
//      Serial.print(state4); 
//      Serial.print("  ");
//      Serial.print(state1); 
//      Serial.println("  ");

  fetch_data();
  parse_data(datain);
//       ps_print();

  feed_states();
  feed();
  stepper_states();
  stepper();
//  minor();
  manualNavigationDecision();

//  if (pidtargetflagkick == false)
//  {
//    kickmotor.setPwm(0);
//  }
//  if (pidretractionflagkick == false)
//  {
//    kickmotor.setPwm(0);
//  }
//  kick_launch();
//  int errkick = kick_pid2();
  //      int errretractkick=kick_pid_retract();
  //
//                 Serial.print("counts ");
//        Serial.print(countskick);
//        Serial.print("  ");
//                Serial.print("error ");
//        Serial.print(errorkick);
//        Serial.println("  ");
//         Serial.print("errorkickretract ");
//        Serial.print(errorkickretract);
//        Serial.println("  ");
  datain = "";
}
