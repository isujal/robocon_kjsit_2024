
void ai0() {
  // ai0 is activated if DigitalPin nr 2 is going from LOW to HIGH
  // Check pin 3 to determine the direction
  if (digitalRead(3) == LOW) {
    countskick++;
  } else {
    countskick--;
  }
}

void ai1() {
  // ai0 is activated if DigitalPin nr 3 is going from LOW to HIGH
  // Check with pin 2 to determine the direction
  if (digitalRead(2) == LOW) {
    countskick--;
  } else {
    countskick++;
  }
}


//   void ai01() {
//  // ai0 is activated if DigitalPin nr 2 is going from LOW to HIGH
//  // Check pin 3 to determine the direction
//  if(digitalRead(18)==LOW) {
//  countsbelt++;
//  }else{
//  countsbelt--;
//  }
//  }
//
//  void ai11() {
//  // ai0 is activated if DigitalPin nr 3 is going from LOW to HIGH
//  // Check with pin 2 to determine the direction
//  if(digitalRead(19)==LOW) {
//  countsbelt--;
//  }else{
//  countsbelt++;
//  }
//  }
//
// void ai0() {
//  // ai0 is activated if DigitalPin nr 2 is going from LOW to HIGH
//  // Check pin 3 to determine the direction
//  if(digitalRead(2)==HIGH){
//     if(digitalRead(3)==LOW) {
//  countskick--;
//  }else{
//  countskick++;
//  }
//  }
//  else{
//    if(digitalRead(3)==HIGH) {
//  countskick--;
//  }else{
//  countskick++;
//  }
//
//  }
//
//  }
//
//  void ai1() {
//  // ai0 is activated if DigitalPin nr 3 is going from LOW to HIGH
//  // Check with pin 2 to determine the direction
//   if(digitalRead(3)==HIGH){
//     if(digitalRead(2)==LOW) {
//  countskick++;
//  }else{
//  countskick--;
//  }
//   }
//   else{
//     if(digitalRead(2)==HIGH) {
//  countskick++;
//  }else{
//  countskick--;
//  }
//
//   }
//
//  }
