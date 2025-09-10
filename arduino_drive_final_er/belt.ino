void belt_states()
{
  if (rr1 == 1)
  {
    currentstaterr1 = 1;


  }
  else {
    currentstaterr1 = 0;

  }
  if (ll1 == 1)
  {
    currentstatell1 = 1;


  }
  else {
    currentstatell1 = 0;

  }

  if (currentstaterr1 != prevstaterr1 && currentstaterr1 == 1) {
    if (beltupflag == false)
    {
      beltupflag = true;
      beltdownflag = false;
      beltholdflag = false;
    }
    else if (beltupflag == true)
    {
      beltupflag = false;
      beltdownflag = false;
      beltholdflag = true;
    }


  }
  prevstaterr1 = currentstaterr1;




  if (currentstatell1 != prevstatell1 && currentstatell1 == 1) {
    if (beltdownflag == false)
    {
      beltupflag = false;
      beltdownflag = true;
      beltholdflag = false;
    }
    else if (beltdownflag == true)
    {
      beltupflag = false;
      beltdownflag = false;
      beltholdflag = true;
    }

  }
  prevstatell1 = currentstatell1;


}
void belt()
{
  if (beltholdflag == true)
  {
    digitalWrite(pwm_belt, LOW);
    //    digitalWrite(pwm_belt, LOW);
  }
  else if (beltupflag == true )

  {
    if ( digitalRead(proximity_pin) == HIGH)
    {
      digitalWrite(dir_belt, HIGH);
      analogWrite(pwm_belt, belt_speed);
    }

    else if (digitalRead(proximity_pin) == LOW)
    {
      delay(25);
      analogWrite(pwm_belt, 0);
      beltholdflag = true;
      beltupflag = false;
      beltdownflag = false;
    
      feedshootflag = true;
      feedretractflag = false;
    }
    //    current_step+=1;

  }


  else if (beltdownflag == true)
  {
    digitalWrite(dir_belt, LOW);
    analogWrite(pwm_belt, belt_speed);
  }
}
