//
//void intake(int speed_fast){
//
//
////   lefthinge.setDir(LOW);
////   righthinge.setDir(HIGH);
////digitalWrite(dir_kick,LOW);
//// kickmotor.setDir(LOW);
//kickmotor.setDir(LOW);
//    kickmotor.setPwm(speed_fast);
//
////  lefthinge.setPwm(speed_fast);
////  righthinge.setPwm(speed_fast);
////   analogWrite(pwm_kick,speed_fast);
//
//
//}
//
//
//
//void retract(int speed_fast){
//
////   lefthinge.setDir(HIGH);
////   righthinge.setDir(LOW);
////    digitalWrite(dir_kick,HIGH);
//kickmotor.setDir(HIGH);
//    kickmotor.setPwm(speed_fast);
////  lefthinge.setPwm(speed_fast);
////  righthinge.setPwm(speed_fast);
//
////     analogWrite(pwm_kick,speed_fast);
//
//
//}
//void kick_launch() {
//
//  if (cir == 1)
//  {
//    currentstatecir = 1;
//
//
//  }
//  else {
//    currentstatecir = 0;
//
//  }
//  if (cro == 1)
//  {
//    currentstatecro = 1;
//
//
//  }
//  else {
//    currentstatecro = 0;
//
//  }
//  if (tri == 1)
//  {
//    currentstatetri = 1;
//
//
//  }
//  else {
//    currentstatetri = 0;
//
//  }
//
//
//  if (squ == 1)
//  {
//    currentstatesqu = 1;
//
//  }
//  else {
//    currentstatesqu = 0;
//
//  }
//
//  if (currentstatecir != prevstatecir && currentstatecir == 1) {
//    
//    
////    pidtargetflagkick = true;
////    setpointkick = setpointshootkick;
////    pidtargetkick = target1kick;
////    startshoot = true;
////    countskick = 0;
//
//   retractionflagkick=false;
//   pidtargetkick=target1kick;
//   startshoot=true;
//   forward = rightforward;
//   backward = rightbackward;
////   delay1 = 50;
////   delay2 = 25;
//   speed_elsekick = 255;
//   
//  }
//  prevstatecir = currentstatecir;
////
//  if (currentstatecro != prevstatecro && currentstatecro == 1) {
//    
//    
////    pidtargetflagkick = true;
////    setpointkick = setpointshootkick;
////    pidtargetkick = target1kick;
////    startshoot = true;
////    countskick = 0;
//
//retractionflagkick=false;
//   pidtargetkick=target1kick;
//   startshoot=true;
//   forward = downforward;
//   backward = downbackward;
////   delay1 = 50;
////   delay2 = 25;
//   speed_elsekick = 220;
//   
//  }
//  prevstatecro = currentstatecro;
//
//
//  if (currentstatetri != prevstatetri && currentstatetri == 1) {
//    
//    
////    pidtargetflagkick = true;
////    setpointkick = setpointshootkick;
////    pidtargetkick = target1kick;
////    startshoot = true;
////    countskick = 0;
//
//retractionflagkick=false;
//   pidtargetkick=target1kick;
//   startshoot=true;
//   forward = centreforward;
//   backward = centrebackward;
////   delay1 = 50;
////   delay2 = 25;
//   speed_elsekick = 150;
//   
//  }
//  prevstatetri = currentstatetri;
//   
//
//
//
//  if (currentstatesqu != prevstatesqu && currentstatesqu == 1) {
//
////    pidretractionflagkick = true;
////    setpointkick = setpointretractkick;
////    pidtargetkick=target2kick;
////    startretract = true;
////    countskick = 0;
//retractionflagkick=false;
//   pidtargetkick=target1kick;
//   startshoot=true;
//   forward = leftforward;
//   backward = leftbackward;
////   delay1 = 50;
////   delay2 = 25;
//   speed_elsekick = 150;
//   
//  }
//  prevstatesqu = currentstatesqu;
//
//}
////int kick_pid_launch() {
////  if ( pidtargetflagkick == true && countskick > setpointkick)
////  {
////    errorkick = target1kick - countskick;
////
////    dedtkick = (errorkick - errorprevkick);
////    errorintkick = errorintkick + errorkick;
////
////    outputkick = kpkick * errorkick + kdkick * dedtkick + kikick * errorintkick;
////    outputkick = abs(outputkick);
////
////    if (errorkick >= 0)
////    {
////
////      kickmotor.setDir(LOW);
////
////    }
////    else
////    {
////
////      kickmotor.setDir(HIGH);
////    }
////
////    //    analogWrite(pwm_1,255);
////    if (outputkick > 255)
////    {
////      //      n = 255;
////
////      kickmotor.setPwm(255);
////
////    }
////    else if (outputkick > 0)
////    {
////
////      kickmotor.setPwm(outputkick);
////
////    }
////    else if (outputkick <= 0)
////    {
////
////      kickmotor.setPwm(0);
////
////    }
////
////    errorprevkick = errorkick;
////  }
////
////  else if (pidtargetflagkick == true)
////  {
////
////    kickmotor.setDir(LOW);
////    kickmotor.setPwm(speed_elsekick);
////  }
////  else if (pidtargetflagkick == false)
////  {
////    kickmotor.setPwm(0);
////  }
////
////  return errorkick;
////}
////
////int kick_pid_retract() {
////  if ( pidretractionflagkick == true && countskick > setpointkick)
////  {
////    errorretractkick = countskick;
////
////    dedtretractkick = (errorretractkick - errorprevkick);
////    errorintretractkick = errorintretractkick + errorkick;
////
////    outputretractkick = kpretractkick * errorretractkick + kdretractkick * dedtretractkick + kiretractkick * errorintretractkick;
////    outputretractkick = abs(outputretractkick);
////
////    if (errorretractkick >= 0)
////    {
////
////      kickmotor.setDir(LOW);
////
////    }
////    else
////    {
////
////      kickmotor.setDir(HIGH);
////    }
////
////    //    analogWrite(pwm_1,255);
////    if (outputretractkick > 255)
////    {
////      //      n = 255;
////
////      kickmotor.setPwm(255);
////
////    }
////    else if (outputretractkick > 0)
////    {
////
////      kickmotor.setPwm(outputretractkick);
////
////    }
////    else if (outputretractkick <= 0)
////    {
////
////      kickmotor.setPwm(0);
////
////    }
////
////    errorprevretractkick = errorretractkick;
////  }
////
////  else if (pidretractionflagkick == true)
////  {
////
////    kickmotor.setDir(HIGH);
////    kickmotor.setPwm(speed_elsekick);
////  }
////  else if (pidretractionflagkick == false)
////  {
////    kickmotor.setPwm(0);
////  }
////
////  return errorretractkick;
////}
//
//int kick_pid2(){
//
//  
////  Serial.print("pid");
//   if( retractionflagkick == false && startshoot==true){
//   retract(forward);
//   delay(delay1);//piche se delay 65//aage se 35
//    retract(backward);
//    delay(delay2); 
//    intake(0);
//    startshoot=false;
//   }
//}
////  if ( pidtargetflagkick == true && countskick > setpointkick)
////  {
////    errorkick = target1kick - countskick;
////
////    dedtkick = (errorkick - errorprevkick);
////    errorintkick = errorintkick + errorkick;
////
////    outputkick = kpkick * errorkick + kdkick * dedtkick + kikick * errorintkick;
////    outputkick = abs(outputkick);
////
////    if (errorkick >= 0)
////    {
////
////      kickmotor.setDir(LOW);
////
////    }
////    else
////    {
////
////      kickmotor.setDir(HIGH);
////    }
////
////    //    analogWrite(pwm_1,255);
////    if (outputkick > 255)
////    {
////      //      n = 255;
////
////      kickmotor.setPwm(255);
////
////    }
////    else if (outputkick > 0)
////    {
////
////      kickmotor.setPwm(outputkick);
////
////    }
////    else if (outputkick <= 0)
////    {
////
////      kickmotor.setPwm(0);
////
////    }
////
////    errorprevkick = errorkick;
////
////      else if (pidtargetflagkick == true)
////  {
////
////    kickmotor.setDir(LOW);
////    kickmotor.setPwm(speed_elsekick);
////  }
////  else if (pidtargetflagkick == false)
////  {
////    kickmotor.setPwm(0);
////  }
////  }
////  
//
////   else if( retractionflagkick == true){
////    
////}
////}
//
//void kick_retract()
//{
//  if (rightt == 1)
//  {
//        kickmotor.setDir(LOW);
//    kickmotor.setPwm(5);
//  }
//   else if (leftt == 1)
//  {
//        kickmotor.setDir(HIGH);
//    kickmotor.setPwm(5);
//  }
//  else
//  {
////        kickmotor.setDir(HIGH);
//    kickmotor.setPwm(0);
//  }
//}
