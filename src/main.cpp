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
bool testing = false;
uint16_t ir_distance_0;
uint16_t ir_distance_2;
uint16_t ir_distance_3;

// Fonction actionner quand le robot s'allume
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

  robot_state = IDLE;
  beep(3);
  delay(200);  
}

// Boucle du robot
void loop() {
  switch (robot_state) {
    case IDLE:
      if (cardPresent()) {
        if (ReadRFID() == 0) {
          robot_state = LOOP;
          deplacement(true);
        }
      }
      else if (testing){
        robot_state = LOOP;
        deplacement(true);
      }
      break;
    
    case LOOP:
      if (etatdeplacement()){
        ir_distance_0 = ROBUS_ReadIR(0);
        ir_distance_2 = ROBUS_ReadIR(2);
        ir_distance_3 = ROBUS_ReadIR(3);
        if (ir_distance_3 >= 500 || ir_distance_2 >= 450 || ir_distance_0 >= 500){
          buffer++;
          if (buffer >= 3){
            stop();
          }
        }
        else{
          buffer = 0;
          deplacement();
        }
      }
      else{
      deplacement();
      }
      if (enddeplacement()) {
        robot_state = IDLE;
      }
      break;
  }
  delay(20); // clock de la boucle
}