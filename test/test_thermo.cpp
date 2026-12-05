#include <Arduino.h>
#include <numpad.h>
#include <ThermoReading.h>

int i = 0;

void setup(){
  Serial.begin(9600);
  ThermoInit();
}
  
void loop(){
  ThermoInit();
  delay(1000);
  Serial.println(ThermoReading());
}