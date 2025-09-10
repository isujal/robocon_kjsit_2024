void stepper()
{
  if (rr1 == 1)
{
       digitalWrite(DIR_PIN, HIGH);
       digitalWrite(DIR_PIN2, LOW);
      for (int i = 0; i < 400; i++) {
    digitalWrite(STEP_PIN, HIGH);
     digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(500);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(500);
//    current_step+=1;
  }
}

 if (ll1 == 1)
{
   digitalWrite(DIR_PIN, LOW);
       digitalWrite(DIR_PIN2, HIGH);
       for (int i = 0; i <400; i++) {
    digitalWrite(STEP_PIN, HIGH);
    digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(500);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(500);
       }
}
//else
//{
//  
//    digitalWrite(STEP_PIN, LOW);
//    digitalWrite(STEP_PIN2, LOW);
//}
}
