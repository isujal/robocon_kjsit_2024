#ifndef Base_chasis_h
#define Base_chasis_h
#include "Arduino.h"


class Base_chasis
{
private:
    int dir_pinc;
    int curr_dir;
    int pwm_pinc;
    int curr_pwm;
    int motor_namec;
    int cha;
    int chb;
    long counterc;
    int clkdirc;
    int anticlkdirc;
    int maxspeed;
  
public:
  Base_chasis(int dir_pin, int curr_dirr, int pwm_pin, int motor_name, int clkdir, int anticlkdir);
  void begin(boolean limit,int maxspeeds);
  int getDir();
  int getPwm();
  void setDir(int dirc);
  void setPwm(int pwm);
  void getName();
  void getCount();
  void rstEnc();
  void updateCounter(long counterInput);
  void setEncPin(int pinac, int pinbc);
  void setClk();
  void setAntiClk();
  void revDir();
  void getMotorDetails();
  void killMotor();
  static void stopMotors(Base_chasis motors[]);

};

#endif