#ifndef Pid_h
#define Pid_h
#include "Arduino.h"


class Pid{
  private:
  bool deadwheel;
  float bound(float x, float x_min, float x_max);
  float err;
  float prev_err;
  float cum_err;
  float rate;
  float setp;
  
  
  
  double curr_time;
  double prev_time;
  double prev_rate;
  double dt;

  double kp;
  double ki;
  double kd;
  double k_encoder;
  int dir;
  

  int dirpin;
//  int dir;
  int refdir;
  int prev_count;
  int count_diff;
  int sp;
  float out;

  int inp;

  public:
  
  Pid(int dirpin1,int &dir1);
  void show();

  void setGains(double kp1,double ki1,double kd1);
  double calculate(int inp1,int &dir1);
  double Rpm(int inp1);
  void setSetPoint(float setp1);
  void resetSetPoint();
  void setEncConst(double k);
 
  
  
  
};
#endif