#include "Arduino.h"
#include "Pid.h"

Pid::Pid(int dirpin1,int &dir1){
 inp=0;
 dirpin=dirpin1;
 refdir=0;
 count_diff=0;
 sp=0;
 prev_time=0;
 prev_count=0;
 prev_rate=0;
 prev_err=0;
 err=0;
 cum_err=0;
 out=0;
 setp=0;
 dir=dir1;
}

void Pid::setGains(double kp1,double ki1,double kd1){
 kp=kp1;
 ki=ki1;
 kd=kd1;
}
void Pid::show(){
    Serial.print(inp);
   Serial.print(',');
   Serial.print(setp);
    Serial.println();
}
void Pid::setSetPoint(float setp1){
 setp=setp1;
}
void Pid::resetSetPoint(){
 setp=0;
}

double Pid::calculate(int inp1,int &dir1){

  dir=dir1;
  inp=inp1;
  err=setp-inp;
  curr_time=millis();
  dt=curr_time-prev_time;
  prev_time=curr_time;
  rate=(err-prev_err)/dt;
 
 if (err>=0){
  if (rate-prev_rate>0){
    if (dir==HIGH)
      dir=LOW;
    else if (dir==LOW)
      dir=HIGH;
  }
 }
 else if(err<0){
    if (rate-prev_rate<0){
    if (dir==HIGH)
      dir=LOW;
    else if (dir==LOW)
      dir=HIGH;
  }
 }

  if(abs(err)<0.1*setp ){
  cum_err +=(err*dt);
  }
  else{
   ki=0;
  }
  out=kp*err +ki*cum_err +kd*rate;

  if(out<0){
    if(out<-255){
   out=255;
  }
  else{
   out=abs(out);
  }
 
  }
 
  else{
  
   out= bound(out, 0, 255);
  }
   prev_err=err;
   prev_rate=rate;
  
   
  return out;
  
}
void Pid::setEncConst(double k){
 k_encoder=k;
}

double Pid::Rpm(int inp1){
  inp=inp1;
   double time1 = millis() -prev_time;
  prev_time=millis();

   if(prev_count !=inp){
  count_diff =prev_count -inp;
   }
  
   if(count_diff <0){
  count_diff = abs(count_diff) ;
      sp =count_diff/time1;

   }

    sp =sp *k_encoder; 
   sp =sp * 60000; //distance travelled in 1 minute
   sp =sp/(200*(22/7)); //Revolutions per minute

    return sp;
}
float Pid::bound(float x, float x_min, float x_max) {
    if (x < x_min) { x = x_min; }
    if (x > x_max) { x = x_max; }
    return x;
}