//void forward_fast(){
//  speed_fast=map(ly, buff2, -128, 0, fast);
//  set_dirX(f);
//  set_dirY(t);
//  set_dirZ(f);
//  set_dirW(t);
//  
//  
//  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
//    Serial.println("Forward fast");
//  
//}
////void forward_slow(){
////  speed_slow = map(ry, buff2, -128, 0, slow);
////  set_dirX(0);
////  set_dirY(1);
////  set_dirZ(0);
////  set_dirW(1);
////  
////  
////  analogWrite(pwm_1,speed_slow);
////  analogWrite(pwm_2,speed_slow);
////  analogWrite(pwm_3,speed_slow);
////  analogWrite(pwm_4,speed_slow);
////    Serial.println("Forward slow");
////  
////}
//void backward_fast(){
//  speed_fast=map(ly, buff1, 127, 0, fast);
//  set_dirX(t);
//  set_dirY(f);
//  set_dirZ(t);
//  set_dirW(f);
//  
//  
//  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
//    Serial.println("Backward fast");
//  
//}
////void backward_slow(){
////  speed_slow = map(ry,buff1, 127, 0,slow);
////  set_dirX(1);
////  set_dirY(0);
////  set_dirZ(1);
////  set_dirW(0);
////  
////  
////  analogWrite(pwm_1,speed_slow);
////  analogWrite(pwm_2,speed_slow);
////  analogWrite(pwm_3,speed_slow);
////  analogWrite(pwm_4,speed_slow);
////    Serial.println("Backward slow");
////  
////}
//void right_fast()
//{
//  speed_fast=map(lx, buff1, 127, 0, fast);
//  set_dirX(f);
//  set_dirY(t);
//  set_dirZ(t);
//  set_dirW(f);
//
//  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
//  Serial.println("Right fast");
//}
//
//
////void right_slow()
////{
////  speed_fast=map(rx, buff1, 127, 0, slow);
//// set_dirX(0);
////  set_dirY(0);
////  set_dirZ(1);
////  set_dirW(1);
////
////  
////  analogWrite(pwm_1,speed_slow);
////  analogWrite(pwm_2,speed_slow);
////  analogWrite(pwm_3,speed_slow);
////  analogWrite(pwm_4,speed_slow);
////  
////  Serial.println("right slow");
////  
////}
//
//void left_fast()
//{
//  speed_fast=map(lx, buff2, -128, 0, fast);
//  set_dirX(t);
//  set_dirY(f);
//  set_dirZ(f);
//  set_dirW(t);
//
//  
//  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
//  Serial.println("left fast");
//  
//}
//
////void left_slow()
////{
////    speed_fast=map(rx, buff2, -128, 0,slow);
////  set_dirX(1);
////  set_dirY(1);
////  set_dirZ(0);
////  set_dirW(0);
////
////  
////  analogWrite(pwm_1,speed_slow);
////  analogWrite(pwm_2,speed_slow);
////  analogWrite(pwm_3,speed_slow);
////  analogWrite(pwm_4,speed_slow);
////  Serial.println("left slow");
////
////}
//void anti_clocky()
//{
//  speed_fast=map(rx, buff2, 127, 0, fast);
////  set_dirX(0);
////  set_dirY(0);
////  set_dirZ(0);
////  set_dirW(0);
//   set_dirX(t);
//  set_dirY(t);
//  set_dirZ(t);
//  set_dirW(t);
//
//  
//  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
//  Serial.println("left fast");
//  
//}
//void clocky()
//{
//  speed_fast=map(rx, buff1, -128, 0, fast);
////  set_dirX(1);
////  set_dirY(1);
////  set_dirZ(1);
////  set_dirW(1);
//set_dirX(f);
//  set_dirY(f );
//  set_dirZ(f);
//  set_dirW(f);
//  
//  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
//  Serial.println("left fast");
//  
//}

//void stepperup()
//{
//  digitalWrite(dirPin,HIGH); // Enables the motor to move in a particular direction
//  for(int x = 0; x < steps; x++) {
//    digitalWrite(stepPin,HIGH); 
//    delayMicroseconds(500); 
//    digitalWrite(stepPin,LOW); 
//    delayMicroseconds(500); 
//  }
//}
////
////void stepperoff()
////{
////  
////}
//
//void stepperdown()
//{
//  digitalWrite(dirPin,LOW); //Changes the direction of rotation
//  for(int x = 0; x < steps; x++) {
//    digitalWrite(stepPin,HIGH);
//    delayMicroseconds(500);
//    digitalWrite(stepPin,LOW);
//    delayMicroseconds(500);
//  }
//}
void kill_motor()
{
  digitalWrite(pwm_1,LOW);
  digitalWrite(pwm_2,LOW);
  digitalWrite(pwm_3,LOW);
  digitalWrite(pwm_4,LOW);
  
}

void pid_catapult()
{
  countss = counts;
    Serial.print("countss = ");
    Serial.println(counts);
//    Serial.println(" ");
//    digitalWrite(dir_1, HIGH);
//    analogWrite(pwm_1,100) ;
    if(countss >= 120)
    {
      error = target1 - countss;
//    Serial.print("countss = ");
//    Serial.print(countss);
//    Serial.print(" ");
//    Serial.print("target = ");
//    Serial.print(target1);
//    Serial.println(" ");
//    Serial.print(kp);
//    currT = micros();
//    float deltaT = (currT - prevT)/( 1.0e6 );
//    prevT = currT;
//    Serial.print("deltaT = ");
//    Serial.print(deltaT);
//    Serial.print(" ");    
//    er = counterf - target;
//    dedt = (error-errorprev)/deltaT;
    dedt = (error-errorprev);
    errorint = errorint + error;
//    Serial.print("errorint = ");
//    Serial.print(ki*errorint);
//    Serial.print(" ");
//    Serial.print("dedt = ");
//    Serial.print(dedt);
//    Serial.print(" ");
//    Serial.print("error = ");
//    Serial.print(error);
//    Serial.print(" ");
    output = kp*error + kd*dedt + ki*errorint;
    output = abs(output);
//    Serial.print("OUTPUT = ");
//    Serial.print(output);
//    Serial.println(" ");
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
    Serial.print("ERROR= ");
    Serial.println(error);
    Serial.print("  ");
//    Serial.print("    Pos1= "); 
//    Serial.print("    A = ");
//    Serial.print(digitalRead(encoderPinA));
//    Serial.print("    B = ");
//    Serial.println(digitalRead(encoderPinB));
    errorprev = error;
//    if (error <= 30)
//    {
//      target1 = 0;
////      digitalWrite(dir_1,HIGH);
//      delay(2000);
//    }
//    delay(2000);
    }
    else 
    {
      digitalWrite(dir_1, HIGH);
      analogWrite(pwm_1,255) ;
    }
}

void reverse_pid_catapult()
{
      if (error >= -50)
    {
      target1 = 50;
//      digitalWrite(dir_1,HIGH);
      delay(2000);
    }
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
