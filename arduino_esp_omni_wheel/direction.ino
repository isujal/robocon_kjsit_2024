// clockwise --- 0  & anticlockwise --- 1

void set_dirX(int dir) 
{
  if(dir == 0)
  {
    digitalWrite(dir_1,HIGH);
    
  }
  else if(dir == 1)
  {
    digitalWrite(dir_1, LOW);
   
  }
}

void set_dirY(int dir) 
{
  if(dir == 0)
  {
    digitalWrite(dir_2,HIGH);
    
  }
  else if(dir == 1)
  {
    digitalWrite(dir_2, LOW);
   
  }
}
void set_dirZ(int dir) 
{
  if(dir == 0)
  {
    digitalWrite(dir_3,HIGH);
    
  }
  else if(dir == 1)
  {
    digitalWrite(dir_3, LOW);
   
  }
}
void set_dirW(int dir) 
{
  if(dir == 0)
  {
    digitalWrite(dir_4,HIGH);
    
  }
  else if(dir == 1)
  {
    digitalWrite(dir_4, LOW);
   
  }
}
