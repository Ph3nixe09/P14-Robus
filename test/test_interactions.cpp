#include <Arduino.h>
#include <numpad.h>
#include <Interactions.h>
#include <LCD.h>
#include <Drivetrain.h>
#include <rfid2.h>
#include <LibRobus.h>
#include <ThermoReading.h>
#include <cardiac.h>

int i = 0;

void setup(){
    Serial.begin(9600);
    BoardInit();
    drivetrainInit();
    rfidInit();
    startLCD();
    ThermoInit();
    cardiacInit();
    delay(200);
}
  
void loop(){
  if (i == 0) {
    interactionsControl(true);
    i = 1;
  }
  interactionsControl();
}