void grip(){
if(tri==1){
  myservoplatform.write(110);
  delay(15);
}
else if(cro==1){

  myservoplatform.write(180);
  delay(15);
}

if(ll1==1){
  digitalWrite(switchpneumatic,HIGH);
}
else if(rr1==1){
   digitalWrite(switchpneumatic,LOW);
}



   
}
