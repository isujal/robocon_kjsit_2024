//
//void kick_states() {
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
//    //    pidtargetflagkick = true;
//    setpointkick = setpointshootkick;
//    //    pidtargetkick = target1kick;
//    //    startshoot = true;
//    countskick = 0;
//
//    retractionflagkick = false;
//    pidtargetkick = target1kick;
//    startshoot = true;
//    forward = leftforward;
//    backward = leftbackward;
//    //   delay1 = 45;
//    //   delay2 = 30;
//    output_max_speed = 240;
//    speed_elsekick =output_max_speed ;
//   
//    //    countskick=0;
//
//  }
//  prevstatecir = currentstatecir;
//  //
//  if (currentstatecro != prevstatecro && currentstatecro == 1) {
//
//
//    //    pidretractionflagkick = true;
//    //    setpointkick = setpointretractkick;
//    //    pidtargetkick=target2kick;
//    //    startretract = true;
//    //        countskick = 0;
//
//
//    retractionflagkick = true;
//    startshoot = false;
//    pidtargetkick = target2kick;
//    speed_elsekick = 30;
//    target2kick += 1;
//
//
//
//
//  }
//  prevstatecro = currentstatecro;
//
//
//  if (currentstatetri != prevstatetri && currentstatetri == 1) {
//
//
//
//
//
//    //    pidtargetflagkick = true;
//    setpointkick = setpointshootkick;
//    //    pidtargetkick = target1kick;
//    //    startshoot = true;
//    countskick = 0;
//
//    retractionflagkick = false;
//    pidtargetkick = target1kick;
//    startshoot = true;
//    forward = rightforward;
//    //    backward = rightbackward;
//    //    delay1 = 47;
//    //    delay2 = 35;
////      output_max_speed = 150;
//    speed_elsekick =   output_max_speed ;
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
//
//
//
//    //    pidtargetflagkick = true;
//    setpointkick = setpointshootkick;
//    //    pidtargetkick = target1kick;
//    //    startshoot = true;
//    countskick = 0;
//
//    retractionflagkick = false;
//    pidtargetkick = target1kick;
//    startshoot = true;
//    forward = centreforward;
//    backward = centrebackward;
//    //    delay1 = 50;
//    //    delay2 = 55;
//      output_max_speed = 90;
//
//    speed_elsekick =   output_max_speed ;
//  
//  }
//  prevstatesqu = currentstatesqu;
//
//}
////int kick_pid_launch() {
////  if ( pidtargetflagkick == true)
////  {
////    if(countskick > setpointkick)
////   {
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
//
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
////      kickmotor.setDir(HIGH);
////
////    }
////    else
////    {
////
////      kickmotor.setDir(LOW);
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
////    kickmotor.setDir(LOW);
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
//int kick_pid2() {
//
//
//  //  Serial.print("pid");
//  if ( retractionflagkick == false && startshoot == true) {
//    //   retract(forward);
//    //   delay(delay1);//piche se delay 65//aage se 35
//    //    retract(backward);
//    //    delay(delay2);
//    //    intake(0);
//    //    startshoot=false;
//    if (countskick > setpointkick )
//    {
//      errorkick = target1kick - countskick;
//      if (errorkick < 50) {
//        kickmotor.setPwm(0);
//      }
//      else {
//        dedtkick = (errorkick - errorprevkick);
//        errorintkick = errorintkick + errorkick;
//
//        outputkick = (kpkick) * errorkick + (0) * dedtkick + (0) * errorintkick;
//        outputkick = abs(outputkick);
//
//        if (errorkick >= 0)
//        {
//
//          kickmotor.setDir(HIGH);
//
//        }
//        else
//        {
//
//          kickmotor.setDir(LOW);
//        }
//
//        //    analogWrite(pwm_1,255);
//        if (outputkick > output_max_speed )
//        {
//          //      n = 255;
//
//          kickmotor.setPwm(output_max_speed);
//
//        }
//        else if (outputkick > 0)
//        {
//
//          kickmotor.setPwm(outputkick);
//
//        }
//        else if (outputkick <= 0)
//        {
//
//          kickmotor.setPwm(0);
//
//        }
//
//        errorprevkick = errorkick;
//
//      }
//
//
//    }
//
//    else
//    {
//
//      kickmotor.setDir(LOW);
//      kickmotor.setPwm(speed_elsekick);
//    }
//    //  else if (pidtargetflagkick == false)
//    //  {
//    //    kickmotor.setPwm(0);
//    //  }
//
//    //  return errorkick;
//
//  }
//
//  else if ( retractionflagkick == true) {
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
//
//  return 1;
//}
