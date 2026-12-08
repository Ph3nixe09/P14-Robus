#include <Arduino.h>
#include <numpad.h>
#include <Interactions.h>
#include <LCD.h>
#include <Drivetrain.h>
#include <rfid2.h>
#include <LibRobus.h>
#include <ThermoReading.h>
#include <cardiac.h>
#include <deplacement.h>
#include <distributor.h>
#include <door.h>

int i = 0;

void setup() {
  Serial.begin(9600);
  BoardInit();
  drivetrainInit();
  rfidInit();
  startLCD();
  ThermoInit();
  cardiacInit();
  servoInit();
  doorInit();
  delay(200);
  beep(1);
}
  
void loop(){
  if (i == 0) {
    interactionsControl(true);
    i = 1;
  }
  interactionsControl();
  delay(20);
}