boolean turnto(double target,double currangle,double kp,double tolerance){

double error=target-currangle;
turn=kp*error;
//Serial.print("turnpower");
 
//  Serial.println(turn);
Serial.println(error);
if(turn>=0){
  clockwisew();
}
else{
  anticlockwisew();
}
Serial.print("turnpower");
 
  Serial.println(abs(turn));


  if(abs(error)<tolerance || abs(turn) < 20){
//    kill_motorw();
//    Serial.println("true");
    return true;
  }else{
//    Serial.println("false");
  return false;
    
  }
}
