#include <Arduino.h>
#include <numpad.h>
#include <Interactions.h>

int i = 0;

void setup(){
  Serial.begin(9600);
}
  
void loop(){
  if (i == 0) {
    interactionsControl(true);
    i = 1;
  }
  interactionsControl();
}