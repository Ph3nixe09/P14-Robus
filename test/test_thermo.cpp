#include <Arduino.h>
#include <numpad.h>
#include <ThermoReading.h>

int i = 0;

void setup(){
  Serial.begin(9600);
  ThermoInit();
}
  
void loop(){
  ThermoReading();
  delay(20);
}