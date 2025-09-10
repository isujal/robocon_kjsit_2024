void fetch_data(){

  
if(Serial.available() > 0) {

  datain= Serial.readStringUntil('!');
}

}
