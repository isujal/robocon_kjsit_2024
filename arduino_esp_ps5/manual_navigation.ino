void forward_fast(){
  speed_fast=map(ly, buff2, -128, 0, fast);
  set_dirX(1);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(0);
  
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
    Serial.println("Forward fast");
  
}
void forward_slow(){
  speed_slow = map(ry, buff2, -128, 0, slow);
  set_dirX(1);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(0);
  
  
  analogWrite(pwm_1,speed_slow);
  analogWrite(pwm_2,speed_slow);
  analogWrite(pwm_3,speed_slow);
  analogWrite(pwm_4,speed_slow);
    Serial.println("Forward slow");
  
}
void backward_fast(){
  speed_fast=map(ly, buff1, 127, 0, fast);
  set_dirX(0);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(1);
  
  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
    Serial.println("Backward fast");
  
}
void backward_slow(){
  speed_slow = map(ry,buff1, 127, 0,slow);
  set_dirX(0);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(1);
  
  
  analogWrite(pwm_1,speed_slow);
  analogWrite(pwm_2,speed_slow);
  analogWrite(pwm_3,speed_slow);
  analogWrite(pwm_4,speed_slow);
    Serial.println("Backward slow");
  
}
void right_fast()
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
  Serial.println("Right fast");
}


void right_slow()
{
  speed_fast=map(rx, buff1, 127, 0, slow);
 set_dirX(1);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(0);

  
  analogWrite(pwm_1,speed_slow);
  analogWrite(pwm_2,speed_slow);
  analogWrite(pwm_3,speed_slow);
  analogWrite(pwm_4,speed_slow);
  
  Serial.println("right slow");
  
}

void left_fast()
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
  Serial.println("left fast");
  
}

void left_slow()
{
    speed_fast=map(rx, buff2, -128, 0,slow);
  set_dirX(0);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(1);

  
  analogWrite(pwm_1,speed_slow);
  analogWrite(pwm_2,speed_slow);
  analogWrite(pwm_3,speed_slow);
  analogWrite(pwm_4,speed_slow);
  Serial.println("left slow");

}

void kill_motor()
{
  digitalWrite(pwm_1,LOW);
  digitalWrite(pwm_2,LOW);
  digitalWrite(pwm_3,LOW);
  digitalWrite(pwm_4,LOW);
  
}
