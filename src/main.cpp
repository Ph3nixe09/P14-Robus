#include <LibRobus.h>
#include <Arduino.h>
#include <Drivetrain.h>
#include <DriveCommands.h>
#include <LED.h>
#include <rfid2.h>
#include <InfraReceiv.h>
#include <door.h>

enum RobotState {
  WAITING_FOR_IR,
  TEST_COMMAND,
  FOLLOWING_LINE,
};

int count;
enum RobotState state;

bool ir_safety = false;
int buffer = 0;
bool testing = true;

// Fonction actionner quand le robot s'allume
void setup() { 
  Serial.begin(9600);
  BoardInit();
  ledInit();
  drivetrainInit();
  rfidInit();
  doorInit();

  state = WAITING_FOR_IR;
  beep(3);
  delay(200);  
}

// Boucle du robot
void loop() {
  if(cardPresent()){
    
    Serial.println(ReadRFID());
  }
  //Safety bumper et infrarouge pour la détection d'obstacle
  if (ir_safety){
    if (getIRFront() > 300){
      buffer ++;
      if (buffer >= 3){
        stop();
        state = WAITING_FOR_IR;
      }
    }
    else{
      buffer = 0;
    }
  }

  switch (state) {
    case WAITING_FOR_IR:
      if (getBumberRear() && testing) { // POUR TESTER
        state = TEST_COMMAND;
        delay(500);  //Pour pas activer le bumper_safety (a enlever sur le final)

      }
      break;
    
    case TEST_COMMAND:
      doorOpen();
      if (endDoor()){
        state = WAITING_FOR_IR;
        doorOff();
      }
      break;
  }
  delay(20); // clock de la boucle
}