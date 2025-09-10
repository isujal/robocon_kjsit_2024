#define JPULSE_PIN 2 // Pin connected to JPULSE of LSA08
#define LINE_SENSOR_PIN A0 // Analog pin for line sensing

void setup() {
  pinMode(JPULSE_PIN, OUTPUT);
  pinMode(LINE_SENSOR_PIN, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Activate the line sensors using JPULSE
  digitalWrite(JPULSE_PIN, HIGH);
  delayMicroseconds(10); // Wait for a short pulse
  digitalWrite(JPULSE_PIN, LOW);
  
  // Read the analog value from the line sensor
  int lineValue = analogRead(LINE_SENSOR_PIN);
  if (lineValue < 700 )
  {
    Serial.println(0);
  }

  if (lineValue > 700 )
  {
    Serial.println(lineValue);
  }
  
  // Print the line sensor value
  
}
