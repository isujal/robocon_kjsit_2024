void manualNavigationDecision()
{
  if (((ly < 127 && ly > -128) || (lx < 127 && lx > -128) || (rx < 127 && rx > -128) ) && (lx > buff1 || lx < buff2 || ly > buff1 || ly < buff2 || rx > buff1 || rx < buff2)) // this condition wasnt working because lx and ly can range from 127 to -128
  {
    if (ly > buff1 && (lx > bufneg && lx < bufpos))
    {
      forwardw();
    }

    else if (ly < buff2 && (lx > bufneg && lx < bufpos))
    {
      backwardw();
    }
    else if (lx > buff1 && (ly > bufneg && ly < bufpos))
    {
      rightw();

    }
    else if (lx < buff2 && (ly > bufneg && ly < bufpos))
    {
      leftw();
    }
    if ( rx > buff1 && (ry > bufneg && ry < bufpos))
    {

      clockwisew();

    }
    else if (rx < buff2 && (ry > bufneg && ry < bufpos))
    {


      anticlockwisew();

    }

  }


  else {
    kill_motorw();
  }
}
