float mapCubic(float x, float inMin, float inMax, float outMin, float outMax) {
  float normalizedX = (x - inMin) / (inMax - inMin);
  float mappedValue = normalizedX * normalizedX * normalizedX * (outMax - outMin) + outMin;
  return mappedValue;
}
void forwardw(){
  speed_fast=map(ly, buff1, 127, 0, slow);
//  set_dirX(0);
//  set_dirY(1);
//  set_dirZ(0);
//  set_dirW(1);

    set_dirX(1);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(0);
  
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
    Serial.println("Forward");
  
}

void backwardw(){
  speed_fast=map(ly, buff2, -128, 0, slow);
//    set_dirX(1);
//  set_dirY(0);
//  set_dirZ(1);
//  set_dirW(0);
  
set_dirX(0);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(1);
  
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
    Serial.println("Backward");
  
}

void rightw()
{
  speed_fast=map(lx, buff1, 127, 0, fast);
  


    set_dirX(1);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(0);
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Right");
}


void leftw()
{
  speed_fast=map(lx, buff2, -128, 0, fast);
  
set_dirX(0);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(1);

  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("left");
  
}


void anticlockwisew()
{
  speed_fast=map(rx, buff2, -128, 0, slow2);


     set_dirX(0);
  set_dirY(1);
  set_dirZ(1);
  set_dirW(0);


  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Anti Clockwise");
}

void clockwisew()
{
  speed_fast=map(rx, buff1, 127, 0, slow2);
  

 
  
  set_dirX(1);
  set_dirY(0);
  set_dirZ(0);
  set_dirW(1);


  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Clockwise");
}


void kill_motorw()
{
  digitalWrite(pwm_1,LOW);
  digitalWrite(pwm_2,LOW);
  digitalWrite(pwm_3,LOW);
  digitalWrite(pwm_4,LOW);
  
}
