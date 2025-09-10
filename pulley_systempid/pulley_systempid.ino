volatile unsigned int temp, counts = 0; //This variable will increase or decrease depending on the rotation of encoder
  #define dir_1 39
#define pwm_1 4         
  int pwmVal;
int target1=190; // 250
int target2=20;
int speed_else=50;
int error,currT,prevT;
int errorprev,dedt;
long int pos=0;
long int countss;
int output,errorint,n,u;
float kp = 0.0001;
float kd = 0;
float ki =  0;
void setup() {
  Serial.begin (9600);
  
  pinMode(dir_1, OUTPUT);
  pinMode(pwm_1, OUTPUT);

  pinMode(2, INPUT_PULLUP); // internal pullup input pin 2 
  
  pinMode(3, INPUT_PULLUP); // internalเป็น pullup input pin 3
//Setting up interrupt
  //A rising pulse from encodenren activated ai0(). AttachInterrupt 0 is DigitalPin nr 2 on moust Arduino.
  attachInterrupt(0, ai0, RISING);
   
  //B rising pulse from encodenren activated ai1(). AttachInterrupt 1 is DigitalPin nr 3 on moust Arduino.
  attachInterrupt(1, ai1, RISING);
  }

  void loop()
  {
    int errpulley = pid_pulley(targetsax);
    targetsax = targetsax+10;
  }
  
   
  int pid_pulley(int target) {
    if(*buttonn presss condition*)
    {
      error = target - countss;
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
    else 
    {
      digitalWrite(dir_1, HIGH);
      analogWrite(pwm_1,speed_else) ;
    }
    return error;
  }

   
  void ai0() {
  // ai0 is activated if DigitalPin nr 2 is going from LOW to HIGH
  // Check pin 3 to determine the direction
  if(digitalRead(3)==LOW) {
  counts++;
  }else{
  counts--;
  }
  }
   
  void ai1() {
  // ai0 is activated if DigitalPin nr 3 is going from LOW to HIGH
  // Check with pin 2 to determine the direction
  if(digitalRead(2)==LOW) {
  counts--;
  }else{
  counts++;
  }
  }
  
