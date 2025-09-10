boolean centres()
{
  
  if(centrestate == 0 && centrestart == 1)
  {
    turntarget = centre;
    modeteleop = false;
    centrestate = 1;
  }
  else if (centrestate == 1)
  {
    
    if (turntoflag == true)
    {
      centrestate = 2;
    }
  }
  else if (centrestate == 2)
  {
    digitalWrite(DIR_PIN, HIGH);
       digitalWrite(DIR_PIN2, HIGH);
      while (centrestate != 3) {
    digitalWrite(STEP_PIN, HIGH);
     digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
//    current_step+=1;
    if (digitalRead(proximity_pin) == HIGH)
    {
      centrestate = 3;
    }
  }
  
}
else if (centrestate == 3)
  {
    
    modeteleop == true;
    centrestart = 0;
    centrestate = 0;
}
return true;
}

boolean centrelefts()
{
  return true;
}

boolean centrerights()
{
  return true;
}
