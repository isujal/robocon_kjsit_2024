void manualNavigationDecision()
{
   
  if( (lx!=0 || ly!=0) ) // this condition wasnt working because lx and ly can range from 127 to -128
  {
 if (ly<buff2 && (lx>bufneg && lx<bufpos))
      {

                 speed_fast=map(ly, buff2, -128, 0, fast);
        backward_fast(speed_fast);
           Serial.println("Backward fast");
      }
   
  else if(ly>buff1 && (lx>bufneg && lx<bufpos))
      {
        speed_fast=map(ly, buff1, 127, 0, fast);
        forward_fast(speed_fast);
        Serial.println("Forward fast");
         
      }
 if(lx<buff2 && (ly>bufneg && ly<bufpos))
      {
          speed_fast=map(lx, buff2, -128, 0, fast);
        left_fast(speed_fast);
          Serial.println("left fast");
      }
  else if(lx>buff1 && (ly>bufneg && ly<bufpos))
      {
          speed_fast=map(lx, buff1, 127, 0, fast);
        right_fast(speed_fast);
          Serial.println("Right fast");
        //Serial.print(lx);
      }

  }

    if(rx>30 ||rx<-30){

            manualRotation();
//           Serial.println("rotate");
      }
      else if((lx<buff1 && lx>buff2) && (ly<buff1 && ly>buff2) ){
        stop_Motors();
        Serial.println("stopMotors");
      }
}
