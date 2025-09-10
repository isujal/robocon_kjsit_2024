//void feed_states()
//{
//  if (rr2 == 1)
//  {
//    currentstaterr2 = 1;
//
//
//  }
//  else {
//    currentstaterr2 = 0;
//
//  }
//  if (ll2 == 1)
//  {
//    currentstatell2 = 1;
//
//
//  }
//  else {
//    currentstatell2 = 0;
//
//  }
//
//  if (currentstaterr2 != prevstaterr2 && currentstaterr2 == 1) {
//    feedshootflag = false;
//    feedretractflag = true;
//  }
//  prevstaterr2 = currentstaterr2;
//
//
//
//
//  if (currentstatell2 != prevstatell2 && currentstatell2 == 1) {
//    feedshootflag = true;
//    feedretractflag = false;
//  }
//  prevstatell2 = currentstatell2;
//}
void feed()
{
//  if (feedshootflag == true && state1 == LOW)
//  {
//    digitalWrite(dir_feed, HIGH);
//    analogWrite(pwm_feed, feed_speed);
//
//    delay(120);
//    analogWrite(pwm_feed, 0);
//    delay(500);
//    analogWrite(pwm_feed, 0);
//    feedshootflag = false;
//    feedretractflag = true;
//  }
//
//  else if (feedshootflag == false && feedretractflag == true )
//  {
//    if (state1 == HIGH) {
//      digitalWrite(dir_feed, LOW);
//      analogWrite(pwm_feed, feed_speed);
//    }
//    else if (state1 == LOW)
//    {
//      analogWrite(pwm_feed, 0);
//    }
//
//
//  }

if(ll2==1){
  digitalWrite(dir_feed, HIGH);
    analogWrite(pwm_feed, feed_speed);

}
else if(rr2==1){
  digitalWrite(dir_feed, LOW);
    analogWrite(pwm_feed, feed_speed);
}
else{
   analogWrite(pwm_feed, 0);
  
}



}
