void pneumatic(){
  if (options == 1)
{
  digitalWrite(switchpneumatic,HIGH);
}
else if (share == 1)
{
    digitalWrite(switchpneumatic,LOW);
}
}
