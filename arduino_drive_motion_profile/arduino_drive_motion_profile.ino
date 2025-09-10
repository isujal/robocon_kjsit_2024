#include <Wire.h>
#include <Base_chasis.h>
#include <Servo.h>
#include <ezButton.h>
#include <Arduino.h>
#include <stdio.h>

#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

ezButton feedlimitSwitch(A3);
ezButton kicklimit(A0);
ezButton rightstepperlimit(A2);
int state1;
int state2;
int state3;
int centrestate = 0, centrerightstate = 0, centreleftstate = 0;
int proximity_pin = 18;
int proximity_pin2 = 52;
//#define LIMIT_SWITCH_PIN 54;

volatile int posi = 0; 
long prevT = 0;
unsigned long int x=0;
 unsigned long RPMTimeCheck = 0;
int TimeDifference=0;
unsigned int EncoderTicksPerMotorRev = 2400, input=0;
float rpml=0, r1=0;

boolean modeflag = false;
boolean  beltholdflag = false;
boolean beltupflag = false;
boolean beltdownflag = false;

boolean feedshootflag = false;
boolean feedretractflag = true;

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



#define BNO055_SAMPLERATE_DELAY_MS (100)
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire);

void displaySensorDetails(void)
{
  sensor_t sensor;
  bno.getSensor(&sensor);
  Serial.println("------------------------------------");
  Serial.print  ("Sensor:       "); Serial.println(sensor.name);
  Serial.print  ("Driver Ver:   "); Serial.println(sensor.version);
  Serial.print  ("Unique ID:    "); Serial.println(sensor.sensor_id);
  Serial.print  ("Max Value:    "); Serial.print(sensor.max_value); Serial.println(" xxx");
  Serial.print  ("Min Value:    "); Serial.print(sensor.min_value); Serial.println(" xxx");
  Serial.print  ("Resolution:   "); Serial.print(sensor.resolution); Serial.println(" xxx");
  Serial.println("------------------------------------");
  Serial.println("");
  delay(500);
}

void displaySensorStatus(void)
{
  /* Get the system status values (mostly for debugging purposes) */
  uint8_t system_status, self_test_results, system_error;
  system_status = self_test_results = system_error = 0;
  bno.getSystemStatus(&system_status, &self_test_results, &system_error);

  /* Display the results in the Serial Monitor */
  Serial.println("");
  Serial.print("System Status: 0x");
  Serial.println(system_status, HEX);
  Serial.print("Self Test:     0x");
  Serial.println(self_test_results, HEX);
  Serial.print("System Error:  0x");
  Serial.println(system_error, HEX);
  Serial.println("");
  delay(500);
}

void displayCalStatus(void)
{
  /* Get the four calibration values (0..3) */
  /* Any sensor data reporting 0 should be ignored, */
  /* 3 means 'fully calibrated" */
  uint8_t system, gyro, accel, mag;
  system = gyro = accel = mag = 0;
  bno.getCalibration(&system, &gyro, &accel, &mag);

  /* The data should be ignored until the system calibration is > 0 */
  Serial.print("\t");
  if (!system)
  {
    Serial.print("! ");
  }

  /* Display the individual values */
  Serial.print("Sys:");
  Serial.print(system, DEC);
  Serial.print(" G:");
  Serial.print(gyro, DEC);
  Serial.print(" A:");
  Serial.print(accel, DEC);
  Serial.print(" M:");
  Serial.print(mag, DEC);
}

int indexA, indexB, indexC, indexD, indexE, indexF, indexG, indexH, indexI, indexJ, indexK, indexL, indexM, indexN, indexO, indexP, indexQ, indexR, indexS;
String data1, data2, data3, data4, data5, data6, data7, data8, data9, data10, data11, data12, data13, data14, data15, data16, data17, data18, data19;
double leftx = 0, lefty = 0, rightx = 0, turntarget = 0; //x->0-256,y->0-255
double x = 0, y = 0, turn = 0, power = 0, theta = 0, leftFront = 0, rightFront = 0, leftBack = 0, rightBack = 0, sine = 0, cose = 0, maxi = 0;


int lx, ly, rx, ry, cro, squ, tri, cir, upp, downn, leftt, rightt, ll1, ll2, rr1, rr2, start, options, share;

int lastButtonState = 0;
int mode = 0, currentstateup = 0, prevstateup = 0, currentstatedown = 0, prevstatedown = 0;

int target_step = 0;
int current_step = 0;

boolean turntoflag = true;
int steps = 800;
boolean attarget = false;

int upc = 0, gripc = 0, lc = 0, rc = 0;
int speedm = 25;
int speed_fast = 0;
int speed_slow = 0;
int speedx = 255;
int fast = 150;
int slow = 90;
int bufpos = 60;
int bufneg = -60;
int buff1 = 50;
int buff2 = -50;
int buffturn = 0.05;
int turnmaxspeed = 50;
int belt_speed = 125;
int feed_speed = 115;
int feed_speed_retract = 50;
double buff = 0.196, gyrodata = 0; //wrt 127 joystick mapping
//double buff=0;
int maxpwm = 255;
String datain, datain1;
const int maxspeed = 255;
int delhigh = 25, dellow = 10;
long currtime = 0, prevtime = 0;


/*-----trigger states-----------*/
int currentstaterr2 = 0, prevstaterr2 = 0, currentstatell2 = 0, prevstatell2 = 0;
int currentstaterr1 = 0, prevstaterr1 = 0, currentstatell1 = 0, prevstatell1 = 0, currentstateoptions = 0, prevstateoptions = 0;
int currentstatecir = 0, prevstatecir = 0, currentstatetri = 0, prevstatetri = 0, currentstatesqu = 0, prevstatesqu = 0, currentstatecro = 0, prevstatecro = 0;
int currentstateupp = 0, prevstateupp = 0, currentstateleftt = 0, prevstateleftt = 0, currentstaterightt = 0, prevstaterightt = 0;
int centreforward = 125, centrebackward = 145, rightforward = 135, rightbackward = 155, leftforward = 110, leftbackward = 140, downforward = 60, downbackward = 80, forward = 0,backward = 0;
double centre = 5.71, centreright = 24.44, centreleft = -18.43; //angles
int centreleftstart = 0, centrestart = 0, centrerightstart = 0;

/*-----kickpid-----------*/
//This variable will increase or decrease depending on the rotation of encoder

//int retractionspeedkick = 30;
//Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
boolean pidtargetflagkick = false, startshoot = false;
int speed_elsekick = 200;
int output_max_speed = 100;

int setpointkick = 0;
int pwmValkick;
int pidtargetkick = 0;
int target1kick = 600; // 220
int target2kick = 0;
int setpointshootkick = 300;
int setpointretractkick = 250;
int errorkick, currTkick, prevTkick;
int errorprevkick, dedtkick;
long int poskick = 0;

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


int delay1 = 0;
int delay2 = 0;
//
//int buzzer = 40;


///*-----kickpid-----------*/
////This variable will increase or decrease depending on the rotation of encoder
//
////int retractionspeedkick = 30;
////Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
//boolean pidtargetflagbelt = false, startshoot = false;
//int speed_elsebelt = 255;
//int setpointbelt = 0;
//int pwmValbelt;
//int pidtargetbelt = 0;
//int target1belt = 1000; // 220
//int target2belt = 600;
//int setpointshootbelt = 500;
//int setpointretractbelt = 250;
//int errorbelt, currTbelt, prevTbelt;
//int errorprevbelt, dedtbelt;
//long int posbelt = 0;
//
//int outputbelt, errorintbelt, nbelt, ubelt;
//float kpbelt = 0.01;//0.1
//float kdbelt = 0;//0.125
//float kibelt =  0;
//
////int buzzer = 40;
//
//
//
///*-----beltpidretfact-----------*/
////This variable will increase or decrease depending on the rotation of encoder
//
//int retractionspeedbelt = 30;
////Base_chasis catapult(39,HIGH,4,5,HIGH,LOW);
//boolean pidretractionflagbelt = false, startretract = false;
//int errorretractbelt, currTretractbelt, prevTretractbelt;
//int errorprevretractbelt, dedtretractbelt;
//
//int outputretractbelt, errorintretractbelt;
//float kpretractbelt = 0.01;//0.1
//float kdretractbelt = 0;//0.125
//float kiretractbelt =  0;
////
////int buzzer = 40;
//
//

/*----------------------Interrupts--------------------------*/
volatile  int temp, countshinge = 0, countskick = 0, countsbelt = 0;


/*---------------------kick motor--------------------------*/
Base_chasis kickmotor(33, HIGH, 7, 7, HIGH, LOW);
//Base_chasis beltmotor(39, HIGH, 4, 8, HIGH, LOW);


/*--------------------------variable declaration--------------------------------*/

// left back X
// left back x
#define dir_1 27
#define pwm_1 10

// right back Y
// right back
#define dir_2 35
#define pwm_2 6

// left front
// left front Z
#define dir_3 37
#define pwm_3 9

// right front W
// right front
#define dir_4 29
#define pwm_4 5

#define dir_belt 31
#define pwm_belt 8

#define dir_feed 39
#define pwm_feed 4


int c = 0;
/*------------------------------------------------------------------------------*/
void setup()
{

  
while (!Serial) delay(10);  // wait for serial port to open!

  Serial.println("Orientation Sensor Test"); Serial.println("");

  /* Initialise the sensor */
  if(!bno.begin())
  {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while(1);
  }

  delay(1000);

  /* Display some basic information on this sensor */
//  displaySensorDetails();

  /* Optional: Display current status */
//  displaySensorStatus();

  bno.setExtCrystalUse(true);
  feedlimitSwitch.setDebounceTime(50);
  kicklimit.setDebounceTime(50);
  rightstepperlimit.setDebounceTime(50);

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
  pinMode(dir_belt, OUTPUT);
  pinMode(pwm_belt, OUTPUT);
  pinMode(dir_feed, OUTPUT);
  pinMode(pwm_feed, OUTPUT);
  pinMode(proximity_pin, INPUT);
  //  pinMode(LIMIT_SWITCH_PIN, INPUT);
  pinMode(switchpneumatic, OUTPUT);
  Serial.begin(115200);
//      Serial.begin(38400);
  Serial2.begin(38400);
  //  myservoleft.attach(12);
  //  myservoright.attach(11);
  myservogripper.attach(12);

  myservoleft.write(173);
  myservoright.write(7);
  //    myservogripper.write(0);

  kickmotor.killMotor();

  kickmotor.begin(true, maxspeed);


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

}
/*------------------------------------------------------------------------------*/

void loop() {
kick_states();
kick_launch();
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

     sensors_event_t event;
  bno.getEvent(&event);

gyrodata = event.orientation.x;

//  displayCalStatus();

  //displaySensorStatus();
  
  delay(BNO055_SAMPLERATE_DELAY_MS);
  
  fetch_data();
  parse_data(datain);

  //      modeps();
//  manualNavigationDecision();

  gyro_states();

  if(turntoflag == true){
  kill_motorw();
}
   
else if(turntoflag == false){
// Serial.print("mode auto");       
  turntoflag=turnto(turntarget,gyrodata,1.5,0.5);
}
Serial.print("TurntoFlag = ");
Serial.print(turntoflag);
Serial.print(" ");
Serial.print("Gyro data = ");
Serial.println(gyrodata);




  datain = "";
}
