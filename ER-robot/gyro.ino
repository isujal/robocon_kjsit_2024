//
//boolean turnto(double target,double currangle,double kp,double tolerance){
//
//  
//  
//
//
//double error=target-currangle;
//turn=kp*error;
////Serial.print("turnpower");
// 
////  Serial.println(turn);
//Serial.println(error);
//if(turn>=0){
//  
//  clocky(abs(turn));
//}
//else{
//  anti_clocky(abs(turn));
//}
//Serial.print("turnpower");
// 
//  Serial.println(abs(turn));
//
////x=(0)/127;
////y=(0)/127;
////
////
////turn=kp*error/127;
//////turn=(rightx)/127;
////power=hypot(x,y);
////theta=atan2(y,x);
////sine=sin(theta- radians(45));
////cose=cos(theta- radians(45));
////maxi=max(abs(sine),abs(cose));
////
////
////leftFront=(power*cose)/maxi +turn;
////rightFront=(power*sine)/maxi -turn;
////leftBack=(power*sine)/maxi +turn;
////rightBack=(power*cose)/maxi -turn;
////
////
////if((power+turn)>1){
////leftFront=leftFront/(power+turn);
////rightFront=rightFront/(power+turn);
////leftBack=leftBack/(power+turn);
////rightBack=rightBack/(power+turn);
////}
////
////if(abs(leftFront)<buffturn )
////{
////  leftFront = 0;
//// }
////else if (leftFront>=buffturn )
////{
////  set_dirZ(0);
////  leftFront = leftFront*maxpwm;
////  
////}
////else if(leftFront<-buffturn )
////{
////  set_dirZ(1);
////  Serial.print("leftFront changed direction");
////  leftFront = -leftFront*maxpwm;
////}
//////
////if(abs(rightFront)<buffturn )
////{
////  rightFront = 0;
//// }
////else if (rightFront>=buffturn )
////{
////  set_dirW(1);
////  rightFront = rightFront*maxpwm;
////  
////}
////else if(rightFront<-buffturn )
////{
////  set_dirW(0);
////  Serial.print("rightFront changed direction");
////  rightFront = -rightFront*maxpwm;
////}
////
////if(abs(leftBack)<buffturn  )
////{
////  leftBack = 0;
//// }
////else if (leftBack>=buffturn )
////{
////  set_dirX(1);
////  leftBack = leftBack*maxpwm;
////  
////}
////else if(leftBack<-buffturn )
////{
////  set_dirX(0);
////  Serial.print("leftBack changed direction");
////  leftBack = -leftBack*maxpwm;
////}
////
////if(abs(rightBack)<buffturn )
////{
////  rightBack = 0;
//// }
////else if (rightBack>=buffturn )
////{
////  set_dirY(0);
////  rightBack = rightBack*maxpwm;
////  
////}
////else if(rightBack<-buffturn )
////{
////  set_dirY(1);
////  Serial.print("rightBack changed direction");
////  rightBack = -rightBack*maxpwm;
////}
////
////if (leftBack > turnmaxspeed )
////{
////  leftBack = turnmaxspeed;
////}
////if (rightBack > turnmaxspeed )
////{
////  rightBack = turnmaxspeed;
////}
////if (leftFront > turnmaxspeed )
////{
////  leftFront = turnmaxspeed;
////}
////if (rightFront > turnmaxspeed )
////{
////  rightFront = turnmaxspeed;
////}
////
//////Serial.print("theta ");
//////Serial.println((int)theta);
//////Serial.print("leftFront ");
//////Serial.println((int)leftBack);
//////Serial.print("rightFront ");
//////Serial.println((int)rightBack);
//////Serial.print("leftBack ");
//////Serial.println((int)leftFront);
//////Serial.print("rightBack ");
//////Serial.println((int)rightFront);
////  analogWrite(pwm_1,(int)leftBack);
////  analogWrite(pwm_2,(int)rightBack);
////  analogWrite(pwm_3,(int)leftFront);
////  analogWrite(pwm_4,(int)rightFront);
//// Serial.println(error);
//  if(abs(error)<tolerance || abs(turn) < 20){
//    kill_motor();
////    Serial.println("true");
//    return true;
//  }else{
////    Serial.println("false");
//  return false;
//    
//  }
//
//
//  
//}
