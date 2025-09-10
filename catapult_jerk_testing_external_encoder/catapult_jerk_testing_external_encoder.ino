volatile unsigned int temp, counts = 0; //This variable will increase or decrease depending on the rotation of encoder
  #define dir_1 33
#define pwm_1 7         
  int pwmVal;
int target1=750; // 250
int target2=20;
int speed_else=150;
int error,currT,prevT;
int errorprev,dedt;
long int pos=0;
long int countss;
int output,errorint,n,u;
float kp = 0 ;//0.152;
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
   
  void loop() {
  // Send the value of counter
//delay(3000);
    countss = counts;
    Serial.println("countss = ");
    Serial.println(counts);
//    if(countss >= 50)
//    {
//      error = target1 - countss;
//    dedt = (error-errorprev);
//    errorint = errorint + error;
//    output = kp*error + kd*dedt + ki*errorint;
//    output = abs(output);
//    if(error >= 0)
//    {
//      digitalWrite(dir_1, HIGH);
//    }
//    else
//    {
//      digitalWrite(dir_1, LOW);
//    }
//    
////    analogWrite(pwm_1,255);
//    if(output>255)
//    {
////      n = 255;
//      analogWrite(pwm_1,255);
//    }
//    else if (output>0)
//    {
//      analogWrite(pwm_1,output);
//    }  
//    else if (output<=0)
//    {
//      analogWrite(pwm_1,0) ; 
//    }
////    Serial.print("ERROR= ");
////    Serial.println(error);
////    Serial.print("  ");
//    errorprev = error;
////    if (error >= -50)
////    {
////      target1 = 50;
//////      digitalWrite(dir_1,HIGH);
////      delay(2000);
////    }
////    delay(2000);
//    }
////    else 
////    {
////      digitalWrite(dir_1, HIGH);
////      analogWrite(pwm_1,speed_else) ;
////    }
  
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
  
