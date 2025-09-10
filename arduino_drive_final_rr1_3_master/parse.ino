void parse_dataxy(String datainxy)
{

indexX=datainxy.indexOf("X");
indexY=datainxy.indexOf("Y");

datax=datainxy.substring(0,indexX);
datay=datainxy.substring(indexX+1,indexY);


x=datax.toInt();
y=datay.toInt();


}
