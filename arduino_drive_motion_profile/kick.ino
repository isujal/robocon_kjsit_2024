
void kick_states() {

  if (cir == 1)
  {
    currentstatecir = 1;


  }
  else {
    currentstatecir = 0;

  }
  if (cro == 1)
  {
    currentstatecro = 1;


  }
  else {
    currentstatecro = 0;

  }
  if (tri == 1)
  {
    currentstatetri = 1;


  }
  else {
    currentstatetri = 0;

  }


  if (squ == 1)
  {
    currentstatesqu = 1;

  }
  else {
    currentstatesqu = 0;

  }

  if (currentstatecir != prevstatecir && currentstatecir == 1) {
    if(kick_flag == true)
    {
      kick_flag = false;
    }
    else if (kick_flag == false)
    {
      kick_flag = true;
    }
  }
  prevstatecir = currentstatecir;
  //
  if (currentstatecro != prevstatecro && currentstatecro == 1) {
    if (kick_flag_2 == true)
    {
      kick_flag_2 = false;
    }
    else if (kick_flag_2 == false)
    {
      kick_flag_2 = true;
    }
  }
  prevstatecro = currentstatecro;


  if (currentstatetri != prevstatetri && currentstatetri == 1) {

    if (kick_flag_3 == true)
    {
      kick_flag_3 = false;
    }
    else if (kick_flag_3 == false)
    {
      kick_flag_3 = true;
    }

  }
  prevstatetri = currentstatetri;




  if (currentstatesqu != prevstatesqu && currentstatesqu == 1) {

    if (kick_flag_4 == true)
    {
      kick_flag_4 = false;
    }
    else if (kick_flag_4 == false)
    {
      kick_flag_4 = true;
    }
  }
  prevstatesqu = currentstatesqu;

}

void kick_launch()
{
  if (kick_flag == true)
  {
     double mn = 0;   /*  start point seconds. */
    double mx = 5;   /*  time seconds */
    double a1 = 15;      double a2 = 20;              /* accel and decel slope  */
    double c1 = 0.8;    double c2 = 4.2;            /* half point of slope  */
    double y1;          double y2;      double y;
    double temp;                                    /* temp variable for calculation */
    double x[1000], f[1000];                        /* this is static allocation */
    int n = 50;                                   /*  assign No. of point plot. */
    int i;
    int pos = 0; 
      for (i = 0; i < n ; i++)  
      {
        temp = double((mx-mn)/(n));
        f[i] = mn + temp * i;
        {
            y1 = 1/(1 + exp(-a1*(f[i]-c1)));      /* S-curve acceleration */
            y2 = 1/(1 + exp(-a2*(f[i]-c2)));      /* S-curve deceleration */
            y  = abs((y1)- y2)*255;               /* absolute and *255 for scale up to PWM */
            {if (y<1){rpml=0;}
            rpml = (rpml + r1) / 2;
            r1=rpml;
            /*PWM analog output pin 9 from y value 0 - 255 */
            kickmotor.setPwm(y);
            Serial.print(y);//,3);    /* print the number */
            Serial.print(" ");
            Serial.print(rpml);
            Serial.println();    
////////////////////////////////////////////Encoder stuff///////

  }
}
      }
  }
  else if (kick_flag == false)
  {
    kickmotor.killMotor();
  }
