#include <Base_chasis.h>
#include <ezButton.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
SoftwareSerial mySerial(20,21);
// #include <FastLED.h>
//
//#define LED_PIN 42     // Pin connected to the data input of the LED strip
//#define NUM_LEDS 30        // Number of LEDs in the strip
//#define LED_TYPE WS2811   // LED strip type
//#define BRIGHTNESS  255
//#define COLOR_ORDER GRB
//CRGB leds[NUM_LEDS];
//#define limitpin A3
#define proximity_pin A8
ezButton feedlimitSwitch(A0);
ezButton downstepperlimit(A4);
//#define kicklimit 20
int centrestate = 0, centrerightstate = 0, centreleftstate = 0;
//int proximity_pin = 18;
int state1;
int state2;
int state3;
int state4;
boolean modeteleop = true;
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

boolean turntoflag = false;
boolean hey = false;
int steps = 14;//10
//int steps2 = 180 ;
//int step_delay2 = 25;
int step_delay = 167;//170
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
int centreforward = 210, centrebackward = 230, rightforward = 250, rightbackward = 255, leftforward = 150, leftbackward = 180, downforward = 180, downbackward = 200, forward = 0,backward = 0;
double centre = 0, centreright = 90, centreleft = -18.43; //angles
int centreleftstart = 0, centrestart = 0, centrerightstart = 0;



/*-----kickpid-----------*/
//This variable will increase or decrease depending on the rotation of encoder

//int retractionspeedkick = 30;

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
int delay1 = 50;
int delay2 = 30;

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
Base_chasis kickmotor(31, HIGH, 8, 7, HIGH, LOW);//dir pin,not req,pwm pin,not req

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
  
//   FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection( TypicalLEDStrip );
//    FastLED.setBrightness(  BRIGHTNESS );// Turn off all LEDs
  feedlimitSwitch.setDebounceTime(50);
  downstepperlimit.setDebounceTime(50);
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

  pinMode(switchpneumatic, OUTPUT);
  Serial.begin(115200);
  mySerial.begin(57600);
  Serial2.begin(38400);
  //    myservoleft.attach(12);
 


  kickmotor.begin(true, maxspeed);
  kickmotor.killMotor();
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



  pinMode(2, INPUT_PULLUP); // internal pullup input pin 2

  pinMode(3, INPUT_PULLUP); // internalเป็น pullup input pin 3
  //Setting up interrupt
  //A rising pulse from encodenren activated ai0(). AttachInterrupt 0 is DigitalPin nr 2 on moust Arduino.
  attachInterrupt(0, ai0, RISING);

  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
  attachInterrupt(1, ai1, RISING);



}
/*------------------------------------------------------------------------------*/

void loop() {

   sensors_event_t event;
  bno.getEvent(&event);

gyrodata = event.orientation.x;

//  displayCalStatus();

  //displaySensorStatus();
  
  delay(BNO055_SAMPLERATE_DELAY_MS);


  send_data();

  fetch_data();
  parse_data(datain);
//       ps_print();

  manualNavigationDecision();
  
gyro_states();

  if(turntoflag == true){
  kill_motorw();
}
   
else if(turntoflag == false){      
  turntoflag=turnto(turntarget,gyrodata,1.5,0.5);
}
//Serial.print("TurntoFlag = ");
//Serial.print(turntoflag);
//Serial.print(" ");
//Serial.print("Hey = ");
//Serial.print(hey);
//Serial.print(" ");
//Serial.print("Gyro data = ");
//Serial.println(gyrodata);
//else 
//{
//  teleop(lx,ly,rx);
//}
if(downn==1){
       retractionflagkick = false;
    startshoot = false;
     kickmotor.setDir(HIGH);
    kickmotor.setPwm(5);
  }
  else if(upp==1){
       retractionflagkick = false;
    startshoot = false;
     kickmotor.setDir(LOW);
    kickmotor.setPwm(5);
  }
  else if( retractionflagkick == false &&
    startshoot == false){
       kickmotor.setDir(HIGH);
    kickmotor.setPwm(0);
      
    }
//   if(leftt==1){
//     kickmotor.setDir(HIGH);
//    kickmotor.setPwm(100);
//  }

  if(leftt==1){
    if ( output_max_speed <=0){
       output_max_speed =0;
       
    }
    else{
       output_max_speed -=1;
    }
   
    
  }
   if(rightt==1){
    if( output_max_speed>=255){
      output_max_speed=255;
      
    }
    else{
      output_max_speed+=1;
    }
     
    
  }
//  kick_launch();
//  kick_retract();
// kick_states();
//kick_pid2();
  //      int errretractkick=kick_pid_retract();
//  //
//                 Serial.print("counts ");
//        Serial.print(countskick);
//        Serial.println("  ");
//                Serial.print("error ");
//        Serial.print(errorkick);
//        Serial.println("  ");
//         Serial.print("errorkickretract ");
//        Serial.print(errorkickretract);
//        Serial.println("  ");
  datain = "";
}
