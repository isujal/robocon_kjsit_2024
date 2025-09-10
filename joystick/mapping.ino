void manual_mapping()
{
  if(x>=600 && x<=1023 && y<=600 && y>=400)
  {
//    motor_val = map(x , 0 , 497 ,0 , 1023 )
Serial.println("one");
  }
  else if(x>=0 && x<=400 && y<=600 && y>=400)
  {
    Serial.println("two");
  }
  else if(x>=400 && x<=600 && y<=1023 && y>=600)
  {
    Serial.println("three");
  }
  else if(x>=400 && x<=600 && y<=400 && y>=0)
  {
    Serial.println("four");
  }
  else if(x==497 && y==511)
  {
    Serial.println("zero");
  }
  else 
  {
    Serial.println("zero");
  }
  
}
