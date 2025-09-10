//void teleop(double lx,double ly,double rx){
//
//  leftx = lx;
//  lefty = ly;
//  rightx = rx; 
//
//x=(leftx)/127;
//y=(lefty)/127;
//turn=((rightx)*0.5)/127;
//power=hypot(x,y);
//theta=atan2(y,x);
//sine=sin(theta- radians(45));
//cose=cos(theta- radians(45));
//maxi=max(abs(sine),abs(cose));
//
//
//leftFront=(power*cose)/maxi +turn;
//rightFront=(power*sine)/maxi -turn;
//leftBack=(power*sine)/maxi +turn;
//rightBack=(power*cose)/maxi -turn;
//
//
//if((power+turn)>1){
//leftFront=leftFront/(power+turn);
//rightFront=rightFront/(power+turn);
//leftBack=leftBack/(power+turn);
//rightBack=rightBack/(power+turn);
//}
//
//if(abs(leftFront)<buff )
//{
//  leftFront = 0;
// }
//else if (leftFront>=buff)
//{
//  set_dirZ(0);
//  leftFront = leftFront*maxpwm;
//  
//}
//else if(leftFront<-buff)
//{
//  set_dirZ(1);
//  Serial.print("leftFront changed direction");
//  leftFront = -leftFront*maxpwm;
//}
////
//if(abs(rightFront)<buff)
//{
//  rightFront = 0;
// }
//else if (rightFront>=buff)
//{
//  set_dirW(1);
//  rightFront = rightFront*maxpwm+10;
//  
//}
//else if(rightFront<-buff)
//{
//  set_dirW(0);
//  Serial.print("rightFront changed direction");
//  rightFront = -rightFront*maxpwm+10;
//}
//
//if(abs(leftBack)<buff )
//{
//  leftBack = 0;
// }
//else if (leftBack>=buff)
//{
//  set_dirX(1);
//  leftBack = leftBack*maxpwm;
//  
//}
//else if(leftBack<-buff)
//{
//  set_dirX(0);
//  Serial.print("leftBack changed direction");
//  leftBack = -leftBack*maxpwm;
//}
//
//if(abs(rightBack)<buff)
//{
//  rightBack = 0;
// }
//else if (rightBack>=buff)
//{
//  set_dirY(0);
//  rightBack = rightBack*maxpwm+10;
//  
//}
//else if(rightBack<-buff)
//{
//  set_dirY(1);
//  Serial.print("rightBack changed direction");
//  rightBack = -rightBack*maxpwm+10;
//}
//
////Serial.print("theta ");
////Serial.println((int)theta);
////Serial.print("leftFront ");
////Serial.println((int)leftBack);
////Serial.print("rightFront ");
////Serial.println((int)rightBack);
////Serial.print("leftBack ");
////Serial.println((int)leftFront);
////Serial.print("rightBack ");
////Serial.println((int)rightFront);
//  analogWrite(pwm_1,(int)leftBack);
//  analogWrite(pwm_2,(int)rightBack);
//  analogWrite(pwm_3,(int)leftFront);
//  analogWrite(pwm_4,(int)rightFront);
//   
//
//}
