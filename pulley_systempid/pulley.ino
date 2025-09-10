 void pulley_launch()
 {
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
    retractionflagpulley=false;
   pidtargetpulley=target1pulley;
   startshoot=true;

    
   }
   prevstatecir=currentstatecir;

   
   

   if(currentstatesqu!=prevstatesqu && currentstatesqu==1){

       retractionflagpulley=true;
   pidtargetpulley=target2pulley;
  
    
   }
   prevstatesqu=currentstatesqu;

 }
  
  int pid_pulley(int target) {
    if(*buttonn presss condition*)
    {
      error = target - countss;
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
    errorprev = error;
    }
    else 
    {
      digitalWrite(dir_1, HIGH);
      analogWrite(pwm_1,speed_else) ;
    }
    return error;
  }
