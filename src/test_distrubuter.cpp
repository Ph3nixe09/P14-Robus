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

int disp = 1;

void setup() {
  Serial.begin(9600);
  BoardInit();
  servoInit();
  delay(200);
  beep(1);
}

void loop() {
    distribute();
    if (endDistributor()) {
        if (disp == 1) {
            disp = 2;
        } else {
            disp = 1;
        }
        distribute(disp);
    }
}



