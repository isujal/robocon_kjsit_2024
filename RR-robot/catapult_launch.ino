void catapult_launch(){

  if(ll2 == 1)
   {
    currentstatell2=1;
    
   }
   else{
     currentstatell2=0;
    
   }
      if(rr2 == 1)
   {
    currentstaterr2=1;
  
   }
   else{
     currentstaterr2=0;
    
   }
   if(currentstatell2!=prevstatell2 && currentstatell2==1){
     retractionflag = false;
    pidtarget=target1;
    
   }
   prevstatell2=currentstatell2;

   
   if(currentstaterr2!=prevstaterr2 && currentstaterr2==1){
      retractionflag = true;
        pidtarget=target2;
   
   }
   prevstaterr2=currentstaterr2;
}
int catapult_pid(){
    if(countscatapult >= 90 && retractionflag == false)
    {
      error = target1 - countscatapult;
      
    dedt = (error-errorprev);
    errorint = errorint + error;

    output = kp*error + kd*dedt + ki*errorint;
    output = abs(output);

    if(error >= 0)
    {
      digitalWrite(dir_1, HIGH);
    }
    else
    {
      digitalWrite(dir_1, LOW);
    }
    
//    analogWrite(pwm_1,255);
    if(output>255)
    {
//      n = 255;
      analogWrite(pwm_1,255);
    }
    else if (output>0)
    {
      analogWrite(pwm_1,output);
    }  
    else if (output<=0)
    {
      analogWrite(pwm_1,0) ; 
    }
//    Serial.print("ERROR= ");
//    Serial.println(error);
//    Serial.print("  ");
    errorprev = error;
    }

    else if (retractionflag == true)
    {
      if (digitalRead(limitpin) == LOW)
      {
        countscatapult = 0;
        analogWrite(pwm_1,0);
      }
      else 
      {
   
        digitalWrite(dir_1,LOW);
//        if(countscatapult<100){
//            analogWrite(pwm_1,0);
//        }
//      else{
        analogWrite(pwm_1,retractionspeed);
//      }
      
//      delay(2000);
      }
      
    }
    else if (retractionflag==false) 
    {
      digitalWrite(dir_1, HIGH);
      analogWrite(pwm_1,speed_else) ;
//        myservoleft.write(90);      
//   myservoright.write(90);
    }

    return error;
}
void shoot_power(){
   if (cir == 1)
   {
    currentstatecir=1;
   

   }
   else{
    currentstatecir=0;
    
   }
  
   if(tri == 1)
   {
    currentstatetri=1;
    
   }
   else{
     currentstatetri=0;
    
   }
   if(squ == 1)
   {
    currentstatesqu=1;
  
   }
   else{
     currentstatesqu=0;
    
   }

   if(currentstatecir!=prevstatecir && currentstatecir==1){
    speed_else=speed_right;

    
   }
   prevstatecir=currentstatecir;

   
   if(currentstatetri!=prevstatetri && currentstatetri==1){
      speed_else=speed_centre;
   
   }
   prevstatetri=currentstatetri;

   if(currentstatesqu!=prevstatesqu && currentstatesqu==1){
     speed_else=speed_left;
    
   }
   prevstatesqu=currentstatesqu;
}
