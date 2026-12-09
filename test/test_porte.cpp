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



enum RobotState {
  IDLE,
  LOOP,
};

int count;
enum RobotState robot_state;

bool ir_safety = true;
int buffer = 0;
bool bumper_safety = false;  //True sur le final
bool testing = true;

// Fonction actionner quand le robot s'allume
void setup() { 
  Serial.begin(9600);
  BoardInit();
  doorInit();
  beep(3);
  delay(200);  
}

// Boucle du robot
void loop() {
  delay(4000);
  doorOpen();
  delay(1000);
  doorOff();
  delay(4000); // clock de la boucle
  doorClose();
  delay(1000);
  doorOff();
}