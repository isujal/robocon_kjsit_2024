void forward(){
  speed_fast=map(ly, buff2, 127, 0, fast);
  set_dirX(1);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(0);
  
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
    Serial.println("Forward");
  
}

void backward(){
  speed_fast=map(ly, buff1, -128, 0, fast);
  set_dirX(0);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(1);
  
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
    Serial.println("Backward");
  
}

void right()
{
  speed_fast=map(lx, buff1, 127, 0, fast);
  set_dirX(1);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(0);

  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Right");
}


void left()
{
  speed_fast=map(lx, buff2, -128, 0, fast);
  set_dirX(0);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(1);

  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("left");
  
}


void anticlockwise()
{
  speed_fast=map(rx, buff2, -128, 0,fast);
  set_dirX(0);
  set_dirY(0);
  set_dirZ(0);
  set_dirW(0);

  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Anti Clockwise");
}

void clockwise()
{
  speed_fast=map(rx, buff1, 127, 0, fast);
  set_dirX(1);
  set_dirY(1);
  set_dirZ(1);
  set_dirW(1);

  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Clockwise");
}


void kill_motor()
{
  digitalWrite(pwm_1,LOW);
  digitalWrite(pwm_2,LOW);
  digitalWrite(pwm_3,LOW);
  digitalWrite(pwm_4,LOW);
  
}
