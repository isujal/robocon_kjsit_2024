//
//void intake(int speed_fast){
//
//
//
//kickmotor.setDir(HIGH);
//    kickmotor.setPwm(speed_fast);
//
//}
//
//
//
//void retract(int speed_fast){
//
//kickmotor.setDir(LOW);
//    kickmotor.setPwm(speed_fast);
//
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
//   forward = 255;
//   backward = 255;
//   delay1 = 60;
//   delay2 = 25;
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
////retractionflagkick=false;
////   pidtargetkick=target1kick;
////   startshoot=true;
////   forward = downforward;
////   backward = downbackward;
//////   delay1 = 50;
//////   delay2 = 25;
////   speed_elsekick = 220;
//
//
//    pidretractionflagkick = true;
//    //    setpointkick = setpointretractkick;
//    //    pidtargetkick=target2kick;
//    //    startretract = true;
//    //        countskick = 0;
//
//
//    retractionflagkick = true;
//    startshoot = false;
////    pidtargetkick = target2kick;
//    speed_elsekick = 30;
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
//   forward = 150;
//   backward = 150;
//   delay1 = 65;
//   delay2 = 25;
//   speed_elsekick = output_max_speed;
//
//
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
//   forward = 90;
//   backward = 90;
//   delay1 = 75;//65
//   delay2 = 25;
//   speed_elsekick = 50;//150
//   
//  }
//  prevstatesqu = currentstatesqu;
//
//}
//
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
//
//    else if ( retractionflagkick == true) {
//
//    errorkick =  countskick - target2kick;
//
//    dedtkick = (errorkick - errorprevkick);
//    errorintkick = errorintkick + errorkick;
//
//    outputkick = 0.137 * errorkick + 0.001 * dedtkick ; // 0.165
//    outputkick = abs(outputkick);
//
//    if (errorkick >= 0)
//    {
//
//      kickmotor.setDir(HIGH);
//      //    kickmotor.setPwm(speed_elsekick);
//
//    }
//    else
//    {
//
//      kickmotor.setDir(LOW);
//      //    kickmotor.setPwm(speed_elsekick);
//    }
//
//    //    analogWrite(pwm_1,255);
//    if (outputkick > 50)
//    {
//      //      n = 255;
//
//      // kickmotor.setDir(HIGH);
//      kickmotor.setPwm(50);
//
//    }
//    else if (outputkick > 0)
//    {
//
//      // kickmotor.setDir(LOW);
//      kickmotor.setPwm(outputkick);
//      // analogWrite(pwm_kick,outputkick);
//
//    }
//    else if (outputkick <= 0)
//    {
//
//      kickmotor.setPwm(0);
//
//    }
//
//    errorprevkick = errorkick;
//  }
//
//}
//
//
