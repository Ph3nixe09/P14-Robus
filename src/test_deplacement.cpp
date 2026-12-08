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

void setup() {
  Serial.begin(9600);
  BoardInit();
  drivetrainInit();
  rfidInit();
  startLCD();
  ThermoInit();
  cardiacInit();
  servoInit();
  delay(200);
  beep(1);
}

void loop() {
  if (getBumberRear()) {      // bumper arrière : démarre le parcours
    deplacement(true);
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