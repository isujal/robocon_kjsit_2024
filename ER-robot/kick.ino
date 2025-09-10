
void intake(int speed_fast){
 
  
//   lefthinge.setDir(LOW);
//   righthinge.setDir(HIGH);
 kickmotor.setDir(LOW);
   
  
//  lefthinge.setPwm(speed_fast);
//  righthinge.setPwm(speed_fast);
   kickmotor.setPwm(speed_fast);
    
  
}



void retract(int speed_fast){ 
  
//   lefthinge.setDir(HIGH);
//   righthinge.setDir(LOW);
    kickmotor.setDir(HIGH);
  
//  lefthinge.setPwm(speed_fast);
//  righthinge.setPwm(speed_fast);

     kickmotor.setPwm(speed_fast);

  
}
void kick_launch(){
  
  if (cir == 1)
   {
    currentstatecir=1;
   

   }
   else{
    currentstatecir=0;
    
   }
  
  
   if(squ == 1)
   {
    currentstatesqu=1;
  
   }
   else{
     currentstatesqu=0;
    
   }

   if(currentstatecir!=prevstatecir && currentstatecir==1){
    retractionflagkick=false;
   pidtargetkick=target1kick;
   startshoot=true;

    
   }
   prevstatecir=currentstatecir;

   
   

   if(currentstatesqu!=prevstatesqu && currentstatesqu==1){

       retractionflagkick=true;
   pidtargetkick=target2kick;
  
    
   }
   prevstatesqu=currentstatesqu;








    if (leftt == 1)
   {
    currentstateleftt=1;
   

   }
   else{
    currentstateleftt=0;
    
   }
  
  
   if(rightt == 1)
   {
    currentstaterightt=1;
  
   }
   else{
     currentstaterightt=0;
    
   }

    if(upp == 1)
   {
    currentstateupp=1;
  
   }
   else{
     currentstateupp=0;
    
   }

   if(currentstateleftt!=prevstateleftt && currentstateleftt==1){
    
  forward=leftforward;
  backward=leftbackward;
    
   }
   prevstateleftt=currentstateleftt;

   
   

   if(currentstaterightt!=prevstaterightt && currentstaterightt==1){

       forward=rightforward;
  backward=rightbackward;
    
   }
   prevstaterightt=currentstaterightt;

   
   if(currentstateupp!=prevstateupp && currentstateupp==1){

      
     forward=centreforward;
  backward=centrebackward;
   }
   prevstateupp=currentstateupp;

}
int kick_pid(){
    if( retractionflagkick == false && countskick>500)
    {
      errorkick = target1kick - countskick;
      
    dedtkick = (errorkick-errorprevkick);
    errorintkick = errorintkick + errorkick;

    outputkick = kpkick*errorkick + kdkick*dedtkick + kikick*errorintkick;
    outputkick = abs(outputkick);

    if(errorkick >= 0)
    {
        
   kickmotor.setDir(LOW);
    
    }
    else
    {
     
   kickmotor.setDir(HIGH);
    }
    
//    analogWrite(pwm_1,255);
    if(outputkick>255)
    {
//      n = 255;
     
 kickmotor.setPwm(255);
  
    }
    else if (outputkick>0)
    {
      
 kickmotor.setPwm(outputkick);
  
    }  
    else if (outputkick<=0)
    {
      
kickmotor.setPwm(0);
  
    }

    errorprevkick = errorkick;
    }

//    else if (retractionflagkick == true)
//    {
//      if (digitalRead(limitpin) == LOW)
//      {
//        countskick = 0;
//        lefthinge.setPwm(0);
//  righthinge.setPwm(0);
//      }
//      else 
//      {
//   
//         lefthinge.setDir(HIGH);
//   righthinge.setDir(LOW);
//  
//
//        lefthinge.setPwm(retractionspeed);
//  righthinge.setPwm(retractionspeed);
//
//
//      }
//      
//    }
    else if (retractionflagkick==false) 
    {
        kickmotor.setDir(LOW);
   kickmotor.setPwm(speed_elsekick);
//        myservoleft.write(90);      
//   myservoright.write(90);
    }

    return errorkick;
}

int kick_pid2(){
   if( retractionflagkick == false && startshoot==true){
   intake(forward);
   delay(55);//piche se delay 65//aage se 35
    retract(backward);
    delay(40);
    retract(0);
    startshoot=false;
   }

   else if( retractionflagkick == true){
    errorkick =  countskick;
      
    dedtkick = (errorkick-errorprevkick);
    errorintkick = errorintkick + errorkick;

    outputkick = kpkick*errorkick + kdkick*dedtkick + kikick*errorintkick;
    outputkick = abs(outputkick);

    if(errorkick >= 0)
    {
        
   kickmotor.setDir(HIGH);
    
    }
    else
    {
     
   kickmotor.setDir(LOW);
    }
    
//    analogWrite(pwm_1,255);
    if(outputkick>255)
    {
//      n = 255;
     
 kickmotor.setPwm(255);
  
    }
    else if (outputkick>0)
    {
      
 kickmotor.setPwm(outputkick);
  
    }  
    else if (outputkick<=0)
    {
      
kickmotor.setPwm(0);
  
    }

    errorprevkick = errorkick;
    }
   
  
  return 1;
}
