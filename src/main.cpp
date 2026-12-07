#include <LibRobus.h>
#include <Arduino.h>
#include <Drivetrain.h>
#include <DriveCommands.h>
#include <rfid2.h>
#include <InfraReceiv.h>
#include <door.h>

enum RobotState {
  WAITING_FOR_IR,
  TEST_COMMAND,
  FOLLOWING_LINE,
  WAIT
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
      if (testing) { // POUR TESTER
        state = TEST_COMMAND;
        door(1);

      }
      break;
    
    case TEST_COMMAND:
      door();
      if (endDoor()){
        state = FOLLOWING_LINE;
        doorOff();
        delay(5000);
        door(2);
      }
      break;
      
    case FOLLOWING_LINE:
      door();
      if (endDoor()){
        state = FOLLOWING_LINE;
        doorOff();
      }
      break;
    
    case WAIT:
    break;
  }
  delay(20); // clock de la boucle
}