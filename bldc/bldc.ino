#include <Servo.h>
Servo esc_signal1;
Servo esc_signal2;

void setup()
{
  esc_signal1.attach(9);  //Specify here the pin number on which the signal pin of ESC is connected.
  esc_signal2.attach(10);
  esc_signal1.write(30);   //ESC arm command. ESCs won't start unless input speed is less during initialization.
   esc_signal2.write(30);
  delay(2000);            //ESC initialization delay.
}

void loop()
{
esc_signal1.write(40);    //Vary this between 40-130 to change the speed of motor. Higher value, higher speed.
esc_signal2 .write(40);
delay(15);
}
