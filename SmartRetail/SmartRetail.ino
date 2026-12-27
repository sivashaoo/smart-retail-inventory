// Sivasahoo | ESP32 + HX711 (Bogde library)
#include <Arduino.h>
#include <HX711.h>
#include <math.h>
HX711 scale;
const int DT=19,SCK=18,LED=2;
const float ITEM_G=100.0f; // replace with measured unit mass
const int LOW_STOCK=3;
float factor=0,filtered=0;
bool calibrated=false,tared=false,initialized=false;
long offset=0;
unsigned long lastReady=0,lastReport=0;
void setup(){
 Serial.begin(115200);pinMode(LED,OUTPUT);
 digitalWrite(LED,HIGH);scale.begin(DT,SCK);
 Serial.println("Empty platform: send t. Then place known mass: send c <grams>.");
 Serial.setTimeout(100);
}
void loop(){
 if(Serial.available()){
 String cmd=Serial.readStringUntil('\n');cmd.trim();
 if(cmd=="t" && scale.wait_ready_timeout(300)){
 offset=scale.read();tared=true;calibrated=false;initialized=false;
 Serial.println("Tared. Place known mass.");
 }else if(cmd.startsWith("c ")&&tared&&scale.wait_ready_timeout(300)){
 float grams=cmd.substring(2).toFloat();
 long delta=scale.read()-offset;
 if(grams>0&&labs(delta)>100){factor=delta/grams;calibrated=true;initialized=false;Serial.println("Calibrated");}
 else Serial.println("Invalid calibration");
 }
 }
 if(scale.is_ready()){
 long raw=scale.read();lastReady=millis();
 if(calibrated){
 float g=(raw-offset)/factor;
 if(!initialized){filtered=g;initialized=true;}else filtered+=0.2f*(g-filtered);
 }
 }
 bool fault=millis()-lastReady>2000;
 bool valid=calibrated&&initialized&&!fault&&isfinite(filtered)&&filtered>=-ITEM_G/2;
 int count=valid?max(0,(int)roundf(filtered/ITEM_G)):0;
 digitalWrite(LED,!valid||count<=LOW_STOCK?HIGH:LOW);
 if(millis()-lastReport>=1000){
 lastReport=millis();
 if(fault)Serial.println("HX711_TIMEOUT");
 else if(!valid)Serial.println("CALIBRATION_REQUIRED_OR_INVALID_WEIGHT");
 else Serial.printf("weight_g=%.1f,estimated_count=%d,status=%s\n",filtered,count,count<=LOW_STOCK?"LOW_STOCK":"OK");
 }
 delay(10);
}
