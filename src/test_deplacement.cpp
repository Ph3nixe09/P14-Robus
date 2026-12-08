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

int first = 0;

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

void loop() {
    if (first == 0){
    char key = getNumpad();
      if (key) { // Une touche a été peser 
        if (key == 'A') {
          first ++;
          deplacement(true);
        }
      }
    }
  // if (getBumberLeft()) {     // bumper avant : arrêt d'urgence
  //   stepdeplacement = false;
  //   stop();
  // }

  deplacement();              // met à jour le parcours

  // if (etat != dernierEtat) {  // affiche seulement quand l'état change
  //   Serial.println(nomsEtats[etat]);
  //   dernierEtat = etat;
  // }

  delay(20);
}