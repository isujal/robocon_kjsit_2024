void simpleNavigationDecision()
{
  if(tri>0 && tri<255 ) // this condition wasnt working because lx and ly can range from 127 to -128
  {
    forward_fastx();
  }
  else if(cro>0 && cro<255)
  {
    backward_fastx();
  }
  else if(cir>0 && cir<255)
  {
    right_fastx();
  }
  else if(squ>0 && squ<255)
  {
    left_fastx();
  }
  else{
    kill_motor();
      }
}
