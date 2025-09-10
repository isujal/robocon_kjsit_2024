void hinge_launch(){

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
     retractionflaghinge = false;
     starthinge=0;
//    pidtargethinge=target1hinge;
    
   }
   prevstatell2=currentstatell2;

   
   if(currentstaterr2!=prevstaterr2 && currentstaterr2==1){
      retractionflaghinge = true;
//        pidtargethinge=target2hinge;
   
   }
   prevstaterr2=currentstaterr2;
}
int hinge_pid(){
    if( retractionflaghinge == false)
    {
      errorhinge = target1hinge - countshinge;
      
    dedthinge = (errorhinge-errorprevhinge);
    errorinthinge = errorinthinge + errorhinge;

    outputhinge = kphinge*errorhinge + kdhinge*dedthinge + kihinge*errorinthinge;
    outputhinge = abs(outputhinge);

    if(errorhinge >= 0)
    {
      //   lefthinge.setDir(LOW);

         lefthinge.setDir(LOW);
   righthinge.setDir(HIGH);
    
    }
    else
    {
         lefthinge.setDir(HIGH);
   righthinge.setDir(LOW);
    }
    
//    analogWrite(pwm_1,255);
    if(outputhinge>255)
    {
//      n = 255;
      lefthinge.setPwm(255);
  righthinge.setPwm(255);
  
    }
    else if (outputhinge>0)
    {
      lefthinge.setPwm(outputhinge);
  righthinge.setPwm(outputhinge);
  
    }  
    else if (outputhinge<=0)
    {
       lefthinge.setPwm(0);
  righthinge.setPwm(0);
  
    }

    errorprevhinge = errorhinge;
    }

    else if (retractionflaghinge == true)
    {
      if (digitalRead(limitpin) == LOW)
      {
        countshinge = 0;
        lefthinge.setPwm(0);
  righthinge.setPwm(0);
      }
      else 
      {
   
         lefthinge.setDir(HIGH);
   righthinge.setDir(LOW);
  

        lefthinge.setPwm(retractionspeedhinge);
  righthinge.setPwm(retractionspeedhinge);


      }
      
    }
//    else if (retractionflaghinge==false) 
//    {
//      digitalWrite(dir_1, HIGH);
//      analogWrite(pwm_1,speed_else) ;
////        myservoleft.write(90);      
////   myservoright.write(90);
//    }

    return errorhinge;
}

int hinge_pid2(){
 if( retractionflaghinge == false)
    {
    lefthinge.setDir(HIGH);
   righthinge.setDir(LOW);
  
      if(digitalRead(limitpinintakeup)==LOW){
       
   lefthinge.setPwm(0);
  righthinge.setPwm(0);
      }
      else if(starthinge==0){
         
   lefthinge.setPwm(160);
  righthinge.setPwm(160);
  delay(1300);
  starthinge=1;
  
      }
      else if(starthinge>=1){
         lefthinge.setPwm(70);
  righthinge.setPwm(70);

      }
     
    }
 else if(retractionflaghinge == true){
     lefthinge.setDir(LOW);
   righthinge.setDir(HIGH);
   
   if(digitalRead(limitpinintakedown)==LOW){
      
   lefthinge.setPwm(0);
  righthinge.setPwm(0);
      }
      else{
     
   lefthinge.setPwm(80);
  righthinge.setPwm(80);
      }
  
 }

  
}
