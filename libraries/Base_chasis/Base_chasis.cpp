#include "Arduino.h"
#include "Base_chasis.h"

  Base_chasis::Base_chasis(int dir_pin, int curr_dirr, int pwm_pin, int motor_name, int clkdir, int anticlkdir)
  {
    dir_pinc=dir_pin;
    curr_dir=curr_dir;
    pwm_pinc=pwm_pin;
    curr_pwm=0;
    motor_namec=motor_name;
    cha=0;
    chb=0;
    counterc=0;
    clkdirc=clkdir;
    anticlkdirc=anticlkdir;
    maxspeed=255;
  }

  int Base_chasis::getDir()
  {
    //Serial.println(curr_dir);
    return curr_dir;
  }
  int Base_chasis::getPwm()
  {
    //Serial.println(curr_pwm);
    return curr_pwm;
  }

  void Base_chasis::setDir(int dirc)
  {
    curr_dir = dirc;
    digitalWrite(dir_pinc, curr_dir);
    curr_dir=dirc;
  }
  void Base_chasis::setPwm(int pwm)
  {
    if(pwm>maxspeed){
      curr_pwm = maxspeed;
    }
    else{
       curr_pwm = pwm;
    }
    
    analogWrite(pwm_pinc, curr_pwm);
    // Serial.println(pwm_pinc);
  }

  void Base_chasis::getName()
  {
    Serial.println(motor_namec);
  }
  void Base_chasis::getCount()
  {
    
    Serial.println(counterc);
  }
  void Base_chasis::rstEnc()
  {
    counterc = 0;
  }
  void Base_chasis::updateCounter(long counterInput)
  {
    counterc = counterInput;
  }
  void Base_chasis::setEncPin(int pinac, int pinbc)
  {
    cha = pinac;
    chb = pinbc;
    pinMode(cha, INPUT_PULLUP);
    pinMode(chb, INPUT_PULLUP);
  }
  void Base_chasis::setClk()
  {
    digitalWrite(dir_pinc, clkdirc);
  }
  void Base_chasis::setAntiClk()
  {
    digitalWrite(dir_pinc, anticlkdirc);
  }
  void Base_chasis::revDir()
  {
    if(curr_dir == 1)
    curr_dir = 0;
    else
    curr_dir = 1;
    digitalWrite(dir_pinc, curr_dir);
  }
  void Base_chasis::getMotorDetails()
  {
    Serial.print(motor_namec);
    Serial.print(" ");
    Serial.print(curr_dir);
    Serial.print(" ");
    Serial.print(curr_pwm);
    Serial.println(" ");
  }
  void Base_chasis::begin(boolean limit,int maxspeeds)
  {
    if (limit==true){
      maxspeed=maxspeeds;
    }
    int a = dir_pinc;
    int b = pwm_pinc;

    pinMode(a,OUTPUT);
    pinMode(b,OUTPUT);
  }
  void Base_chasis::killMotor()
  {
    analogWrite(pwm_pinc, 0);
  }
  static void Base_chasis::stopMotors(Base_chasis motors[]){
for (byte i = 0; i < sizeof(motors) - 1; i++) {
    motors[i].killMotor();
  }
  }