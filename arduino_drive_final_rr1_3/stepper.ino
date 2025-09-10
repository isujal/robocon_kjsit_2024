//void stepper_states()
// {
//  if (rr1 == 1)
//  {
//    currentstaterr1 = 1;
//
//
//  }
//  else {
//    currentstaterr1 = 0;
//
//  }
//  if (ll1 == 1)
//  {
//    currentstatell1 = 1;
//    
//
//
//  }
//  else {
//    currentstatell1 = 0;
//
//  }
// 
//    if (currentstaterr1 != prevstaterr1 && currentstaterr1 == 1) {
//      if (stepperupflag==false)
//      {
//       stepperupflag = true;
//       stepperdownflag=false;
//       stepperholdflag=false;
//      }
//      else if (stepperupflag==true)
//      {
//        stepperupflag = false;
//       stepperdownflag=false;
//       stepperholdflag=true;
//      }
//
//      
//  }
//  prevstaterr1 = currentstaterr1;
//   
//
//
//
//  if (currentstatell1 != prevstatell1 && currentstatell1 == 1) {
//if (stepperdownflag==false)
//      {
//       stepperupflag = false;
//       stepperdownflag=true;
//        stepperholdflag=false;
//      }
//      else if (stepperdownflag==true)
//      {
//        stepperupflag = false;
//       stepperdownflag=false;
//       stepperholdflag=true;
//      }
//
//  }
//  prevstatell1 = currentstatell1;
//     
//
//}
//void stepper()
//{
//  if(stepperholdflag == true)
//  {
////     fill_solid(leds, NUM_LEDS, CRGB::Black);
////
////  FastLED.show();
//    digitalWrite(STEP_PIN, LOW);
//    digitalWrite(STEP_PIN2, LOW);
//    
//  }
//  else if (stepperupflag == true )
//  
//{
//  if ( digitalRead(proximity_pin)==HIGH)
//  {
//    
//     digitalWrite(DIR_PIN, LOW);
//       digitalWrite(DIR_PIN2, HIGH);
//      for (int i = 0; i < steps; i++) {
// 
//    digitalWrite(STEP_PIN, HIGH);
//     digitalWrite(STEP_PIN2, HIGH);
//    delayMicroseconds(step_delay);
//    digitalWrite(STEP_PIN, LOW);
//    digitalWrite(STEP_PIN2, LOW);
//    delayMicroseconds(step_delay);
//  }  
//  }
//      else if (digitalRead(proximity_pin)==LOW)
//{
////    for( int i = 0; i < NUM_LEDS; ++i) {
////    leds[i] = CRGB::Red; 
////   }// Wait for 1 second
////     FastLED.show();
//         digitalWrite(STEP_PIN, LOW);
//    digitalWrite(STEP_PIN2, LOW);
//  stepperholdflag=true;
//  stepperupflag=false;
//  stepperdownflag = false;
//  delay(500);
//  feedshootflag = true;
//  feedretractflag = false;
//}
////    current_step+=1;
//
//}
//
//
//else if (stepperdownflag == true)
//{
//if (state4==HIGH)
//{
//   digitalWrite(DIR_PIN, HIGH);
//       digitalWrite(DIR_PIN2, LOW);
//       for (int i = 0; i <steps; i++) {
//        
//
//    digitalWrite(STEP_PIN, HIGH);
//    digitalWrite(STEP_PIN2, HIGH);
//    delayMicroseconds(step_delay);
//    digitalWrite(STEP_PIN, LOW);
//    delayMicroseconds(0);
//    digitalWrite(STEP_PIN2, LOW);
//    delayMicroseconds(step_delay);
//    
//       }
//}
//else
//{
//    digitalWrite(STEP_PIN, LOW);
//    digitalWrite(STEP_PIN2, LOW);
////       for( int i = 0; i < NUM_LEDS; ++i) {
////    leds[i] = CRGB::Green; 
////   }
////   
////   // Green color
////
////  // Update the LED strip
////  FastLED.show();
//}
//}
//
//
//
//}
