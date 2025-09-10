void clockwise()
{

 
speed_slow=map(rx, 30, 127, 0, rotate_fast);

    leftFront.setDir(LOW);
  leftBack.setDir(HIGH);
   rightFront.setDir(LOW);
   rightBack.setDir(HIGH);
  
  leftFront.setPwm(speed_slow);
  leftBack.setPwm(speed_slow);
  rightFront.setPwm(speed_slow);
  rightBack.setPwm(speed_slow);

  Serial.println("CLockwise");

  
}



void anticlockwise()
{
speed_slow=map(rx, -30, -128, 0, rotate_fast);



  leftFront.setDir(HIGH);
  leftBack.setDir(LOW);
   rightFront.setDir(HIGH);
   rightBack.setDir(LOW);
  
  
  leftFront.setPwm(speed_slow);
  leftBack.setPwm(speed_slow);
  rightFront.setPwm(speed_slow);
  rightBack.setPwm(speed_slow);

  Serial.println("Anti-CLockwise");

  
}
void manualRotation()
{
  if (rx>30)
  {
    clockwise();
  }
  else if(rx<-30)
  {
    anticlockwise();
  }
}
