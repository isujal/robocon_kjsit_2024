void forward_fastx(){
//  speed_fast=map(ly, buff2, -128, 0, fast);
  set_dirX(1);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(0);
  
  
  analogWrite(pwm_1,speedx);
  analogWrite(pwm_2,speedx);
  analogWrite(pwm_3,speedx);
  analogWrite(pwm_4,speedx);
    Serial.println("Forward fast");
  
}
void backward_fastx(){
//  speed_fast=map(ly, buff1, 127, 0, fast);
  set_dirX(0);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(1);
  
  
  analogWrite(pwm_1,speedx);
  analogWrite(pwm_2,speedx);
  analogWrite(pwm_3,speedx);
  analogWrite(pwm_4,speedx);
    Serial.println("Backward fast");
  
}
void right_fastx()
{
//  speed_fast=map(lx, buff1, 127, 0, fast);
  set_dirX(0);
  set_dirY(0);
  set_dirZ(1);
  set_dirW(1);

  analogWrite(pwm_1,speedx);
  analogWrite(pwm_2,speedx);
  analogWrite(pwm_3,speedx);
  analogWrite(pwm_4,speedx);
  Serial.println("Right fast");
}
void left_fastx()
{
//  speed_fast=map(lx, buff2, -128, 0, fast);
  set_dirX(1);
  set_dirY(1);
  set_dirZ(0);
  set_dirW(0);

  
  analogWrite(pwm_1,speedx);
  analogWrite(pwm_2,speedx);
  analogWrite(pwm_3,speedx);
  analogWrite(pwm_4,speedx);
//  Serial.println("left fast");
  
}
void anti_clockx()
{
//  speed_fast=map(lx, buff2, -128, 0, fast);
  set_dirX(1);
  set_dirY(1);
  set_dirZ(1);
  set_dirW(1);

  
  analogWrite(pwm_1,speedx);
  analogWrite(pwm_2,speedx);
  analogWrite(pwm_3,speedx);
  analogWrite(pwm_4,speedx);
//  Serial.println("left fast");
  
}
void clockx()
{
//  speed_fast=map(lx, buff2, -128, 0, fast);
  set_dirX(0);
  set_dirY(0);
  set_dirZ(0);
  set_dirW(0);

  
  analogWrite(pwm_1,speedx);
  analogWrite(pwm_2,speedx);
  analogWrite(pwm_3,speedx);
  analogWrite(pwm_4,speedx);
  Serial.println("left fast");
  
}

//void kill_motor()
//{
//  digitalWrite(pwm_1,LOW);
//  digitalWrite(pwm_2,LOW);
//  digitalWrite(pwm_3,LOW);
//  digitalWrite(pwm_4,LOW);
//  
//}
