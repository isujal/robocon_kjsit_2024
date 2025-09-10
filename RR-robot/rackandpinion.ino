void rackandpinion(){
   if (rr1 == 1)
{
       digitalWrite(DIR_PIN, HIGH);
       digitalWrite(DIR_PIN2, HIGH);
      for (int i = 0; i < 10; i++) {
    digitalWrite(STEP_PIN, HIGH);
     digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
//    current_step+=1;
  }
}

if (ll1 == 1)
{
   digitalWrite(DIR_PIN, LOW);
       digitalWrite(DIR_PIN2, LOW);
       for (int i = 0; i <10; i++) {
    digitalWrite(STEP_PIN, HIGH);
    digitalWrite(STEP_PIN2, HIGH);
    delayMicroseconds(50);
    digitalWrite(STEP_PIN, LOW);
    digitalWrite(STEP_PIN2, LOW);
    delayMicroseconds(50);
       }
}
}
