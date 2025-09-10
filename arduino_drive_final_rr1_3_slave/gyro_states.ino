void gyro_states()
{
  if(cir == 1)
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
    if (hey == true)
    {
      turntoflag = false;
      centrerightstart=1;
      turntarget=centreright;
      hey = false;
    }
    else if (hey == false)
    {
      hey = true;
    }
    
   }
   prevstatecir=currentstatecir;

   
   if(currentstatesqu!=prevstatesqu && currentstatesqu==1){
    if (hey == true)
    {
      turntoflag = false;
      centrestart=1;
      turntarget=centre;
      hey = false;
    }
    else if (hey == false)
    {
      hey = true;
    }
    
   }
   prevstatesqu=currentstatesqu;
}
