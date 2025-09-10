void minor()
{
  if (upp == 1)
  {
    digitalWrite(dir_belt, HIGH);
    analogWrite(pwm_belt, 100);
  }
  else if (downn == 1)
  {
    digitalWrite(dir_belt, LOW);
    analogWrite(pwm_belt, 100);
  }
  else if (leftt == 1 || rightt == 1) {
    analogWrite(pwm_belt, 0);
  }

}
