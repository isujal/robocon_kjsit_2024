void forward(){
  speed_fast=map(ly, buff2, -128, 0, fast);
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
void diagonal_one(){
  speed_fast = map(ry, buff2, -128, 0, fast);
  set_dirX(0);
//  set_dirY(1);
  set_dirZ(1);
//  set_dirW(0);
  
  
  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
    Serial.println("Diagonal One");
  
}
void backward(){
  speed_fast=map(ly, buff1, 127, 0, fast);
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
void diagonal_three(){
  speed_fast = map(ry,buff1, 127, 0,fast);
  set_dirX(1);
//  set_dirY(0);
  set_dirZ(0);
//  set_dirW(1);
  
  
  analogWrite(pwm_1,speed_fast);
//  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
//  analogWrite(pwm_4,speed_fast);
    Serial.println("Diagonal three");
  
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


void diagonal_four()
{
  speed_fast=map(rx, buff1, 127, 0, fast);
// set_dirX(0);
  set_dirY(0);
//  set_dirZ(1);
  set_dirW(1);

  
//  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  
  Serial.println("Diagonal Four");
  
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

void diagonal_two()
{
    speed_fast=map(rx, buff2, -128, 0,fast);
//  set_dirX(1);
  set_dirY(1);
//  set_dirZ(0);
  set_dirW(0);

  
//  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
//  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Diagonal Two");

}

void anticlockwise()
{
  speed_fast=map(rx, buff2, -128, 0,fast);
  set_dirX(1);
  set_dirY(1);
  set_dirZ(1);
  set_dirW(1);

  
  analogWrite(pwm_1,speed_fast);
  analogWrite(pwm_2,speed_fast);
  analogWrite(pwm_3,speed_fast);
  analogWrite(pwm_4,speed_fast);
  Serial.println("Anti Clockwise");
}

void clockwise()
{
  speed_fast=map(rx, buff1, 127, 0, fast);
  set_dirX(0);
  set_dirY(0);
  set_dirZ(0);
  set_dirW(0);

  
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
