#include <Arduino.h>
#include <numpad.h>
#include <Interactions.h>
#include <LCD.h>

int i = 0;

void setup(){
  Serial.begin(9600);
  startLCD();
  LCD("BALLS", "", "", "");
}
  
void loop(){
  LCD("BALLS", "", "", "");
  delay(1000);
  // if (i == 0) {
  //   interactionsControl(true);
  //   i = 1;
  // }
  // interactionsControl();
}