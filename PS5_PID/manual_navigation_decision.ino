  void manualNavigationDecision()
{
  if(((ly<127 && ly>-128)|| (lx<127 && lx>-128)|| (rx<127 && rx>-128) ) && (lx>buff1 || lx<buff2 || ly>buff1 || ly<buff2 ||rx>buff1 || rx<buff2)) // this condition wasnt working because lx and ly can range from 127 to -128
  {
 if (ly<buff2 && (lx>bufneg && lx<bufpos))
      {
        forward_fast();
      }
   
  else if(ly>buff1 && (lx>bufneg && lx<bufpos))
      {
        backward_fast();
      }
  else if(lx<buff2 && (ly>bufneg && ly<bufpos))
      {
        left_fast();
      }
  else if(lx>buff1 && (ly>bufneg && ly<bufpos))
      {
        right_fast();
        //Serial.print(lx);
      }
  if( rx<buff2 && (ry>bufneg && ry<bufpos))
  {
    clocky();
  }
  else if(rx>buff1 && (ry>bufneg && ry<bufpos))
  {
    anti_clocky();
  }

  }

//  if (options == 1)
//  {
//    tone(buzzer,HIGH);
//  }
//  else if (options == 0)
//  {
//    noTone(buzzer);
//  }
// if(upp == 1)
// {
//  stepperup();
// }
// else if(downn == 1)
// {
//  stepperdown();
// }
 
   else{
    kill_motor();
      }
}
