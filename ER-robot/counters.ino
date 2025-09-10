 
 void ai0() {
  // ai0 is activated if DigitalPin nr 2 is going from LOW to HIGH
  // Check pin 3 to determine the direction
  if(digitalRead(2)==HIGH){
     if(digitalRead(3)==LOW) {
  countskick--;
  }else{
  countskick++;
  }
  }
  else{
    if(digitalRead(3)==HIGH) {
  countskick--;
  }else{
  countskick++;
  }
    
  }
 
  }
   
  void ai1() {
  // ai0 is activated if DigitalPin nr 3 is going from LOW to HIGH
  // Check with pin 2 to determine the direction
   if(digitalRead(3)==HIGH){
     if(digitalRead(2)==LOW) {
  countskick++;
  }else{
  countskick--;
  }
   }
   else{
     if(digitalRead(2)==HIGH) {
  countskick++;
  }else{
  countskick--;
  }
    
   }
 
  }



//
//   
// void aii0() {
//  // ai0 is activated if DigitalPin nr 2 is going from LOW to HIGH
//  // Check pin 3 to determine the direction
//  if(digitalRead(5)==HIGH){
//     if(digitalRead(6)==LOW) {
//  countshinge--;
//  }else{
// countshinge++;
//  }
//  }
//  else{
//    if(digitalRead(6)==HIGH) {
//  countshinge--;
//  }else{
//  countshinge++;
//  }
//    
//  }
// 
//  }
//   
//  void aii1() {
//  // ai0 is activated if DigitalPin nr 3 is going from LOW to HIGH
//  // Check with pin 2 to determine the direction
//   if(digitalRead(6)==HIGH){
//     if(digitalRead(5)==LOW) {
//  countshinge++;
//  }else{
//  countshinge--;
//  }
//   }
//   else{
//     if(digitalRead(5)==HIGH) {
//  countshinge++;
//  }else{
//  countshinge--;
//  }
//    
//   }
// 
//  }
