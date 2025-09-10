void fetch_dataxy(){

  
if(mySerial.available() > 0) {

  datainxy= mySerial.readStringUntil('!');
}

}
