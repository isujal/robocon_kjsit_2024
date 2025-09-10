#include<Servo.h>
#include <ezButton.h>

ezButton limit_whitecap(8);
ezButton limit_orangecap(9);
ezButton limit_shuttle(10);


int const R = 5;
int const G = 4;
int const Y = 6;
int const W =  7;


int limit_whitecap_read = 0;
int limit_orangecap_read = 0;
int limit_shuttle_read = 0;

int phase = 0;

Servo setup_servo;

void setup() {
  // put your setup code here, to run once:
  
Serial.begin(9600);
  limit_whitecap.setDebounceTime(50); // set debounce time to 50 milliseconds
  limit_orangecap.setDebounceTime(50); // set debounce time to 50 milliseconds
  limit_shuttle.setDebounceTime(50); // set debounce time to 50 milliseconds
  
setup_servo.attach(11);
//pinMode(limit_whitecap, INPUT);
//pinMode(limit_orangecap, INPUT);
//pinMode(limit_shuttle, INPUT);
pinMode(R, OUTPUT);
pinMode(G, OUTPUT);
pinMode(Y, OUTPUT);
pinMode(W,OUTPUT);
setup_servo.write(0);
delay(1000);
setup_servo.write(90);
white();
}

void loop() {
  // put your main code here, to run repeatedly:
 limit_whitecap.loop();
 limit_orangecap.loop();
 limit_shuttle.loop();

limit_whitecap_read = limit_whitecap.getState();
limit_orangecap_read = limit_orangecap.getState();
limit_shuttle_read = limit_shuttle.getState();

Serial.print("whitecap = ");
Serial.print(limit_whitecap_read);
Serial.print("   orangecap = ");
Serial.print(limit_orangecap_read);
Serial.print("   shuttle = ");
Serial.print(limit_shuttle_read);
Serial.println(" ");

if (limit_shuttle_read == 0 && phase == 0)
{
  phase = 1;
} 
else if (limit_whitecap_read == 0 && phase == 1)
{
  phase = 2;
}
else if (limit_orangecap_read == 0 && phase == 2)
{
  phase = 3;
}

if (phase == 0)
{
  white();
} 
else if (phase == 1)
{
  red();
}
else if (phase == 2)
{
  yellow();
} 
else if (phase == 3)
{
  green();
  setup_servo.write(0);
  delay(50);
}

// Serial.println(phase);

}

void red()
{
  digitalWrite(R,HIGH);
}
void green()
{
  digitalWrite(G,HIGH);
}
void yellow()
{

  digitalWrite(Y,HIGH);
}
void white()
{
  digitalWrite(W,HIGH);
}
