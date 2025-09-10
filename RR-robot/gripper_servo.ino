void grip(){
   if (rightt == 1)
{
  myservogripper.write(15); 
}
else if (leftt == 1)
{
  myservogripper.write(25);
}

}
