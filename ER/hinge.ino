//void hinge_launch(){
//
//  if(ll2 == 1)
//   {
//    currentstatell2=1;
//    
//   }
//   else{
//     currentstatell2=0;
//    
//   }
//      if(rr2 == 1)
//   {
//    currentstaterr2=1;
//  
//   }
//   else{
//     currentstaterr2=0;
//    
//   }
//   if(currentstatell2!=prevstatell2 && currentstatell2==1){
//     retractionflaghinge = false;
//     starthinge=0;
//     for (target1hinge = 0, target1hinge<220)
//     {
//      target1hinge = target1hinge + 20;
//     }
//     hinge_target = target1hinge;
////    pidtargethinge=target1hinge;
//    
//   }
//   prevstatell2=currentstatell2;
//
//   
//   if(currentstaterr2!=prevstaterr2 && currentstaterr2==1){
//      retractionflaghinge = true;
////        pidtargethinge=target2hinge;
//   
//   }
//   prevstaterr2=currentstaterr2;
//}
//int hinge_pid(int hinge_target){
//    if( retractionflaghinge == false)
//    {
//      errorhinge = hinge_target - countshinge;
//      
//    dedthinge = (errorhinge-errorprevhinge);
//    errorinthinge = errorinthinge + errorhinge;
//
//    outputhinge = kphinge*errorhinge + kdhinge*dedthinge + kihinge*errorinthinge;
//    outputhinge = abs(outputhinge);
//
//    if(errorhinge >= 0)
//    {
//      //   lefthinge.setDir(LOW);
//
//         hinge.setDir(LOW);
//    
//    }
//    else
//    {
//         hinge.setDir(HIGH);
//    }
//    
////    analogWrite(pwm_1,255);
//    if(outputhinge>255)
//    {
////      n = 255;
//      hinge.setPwm(50);
//  
//    }
//    else if (outputhinge>0)
//    {
//      hinge.setPwm(outputhinge);
//  
//    }  
//    else if (outputhinge<=0)
//    {
//       hinge.setPwm(0);
//  
//    }
//
//    errorprevhinge = errorhinge;
//    }
//
//    else if (retractionflaghinge == true)
//    {
//      if (digitalRead(limitpin) == LOW)
//      {
//        countshinge = 0;
//        hinge.setPwm(0);
//      }
//      else 
//      {
//   
//         hinge.setDir(HIGH);
//  
//
//        hinge.setPwm(retractionspeedhinge);
//
//
//      }
//      
//    }
//
//    return errorhinge;
//}
//
//
//  
