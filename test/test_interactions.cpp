#include <Arduino.h>
#include <numpad.h>
#include <Interactions.h>

void setup(){
  Serial.begin(9600);
  interactionsControl(true);
}
  
void loop(){
    interactionsControl();
}