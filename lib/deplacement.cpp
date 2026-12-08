#include <Arduino.h>
#include <LibRobus.h>
#include <Drivetrain.h>
#include <DriveCommands.h>   
#include <Interactions.h>

const unsigned long DUREE_RETOUR_MS = 9750;
int nbChambre = 0;
int coteChambre = 0;   // -1 = gauche, +1 = droite
bool stepdeplacement;
unsigned long tempsDebut = 0;
extern float I;
extern float last_time;
extern float last_error;

void resetSuiviLigne() {
  I = 0;
  last_error = 0;
  last_time = millis();
}

enum Etat {
  LIGNE_MILIEU,
  AVANCER_INTERSECTION,
  TOURNER_VERS_CHAMBRE,
  PROGRAMME_INTERACTION,
  AVANCER_INTERACTION,
  ATTENTE,
  TOURNER_VERS_MILIEU,
  INTERSECTION,
  DEMI_TOUR_FINAL,
  RETOUR_DEPART,
  FIN
};

Etat etat = LIGNE_MILIEU;



void deplacement(bool init = false) {
   if (init) {
      stepdeplacement = true;
      nbChambre = 0;
      coteChambre = 0;
       resetSuiviLigne(); 
      etat = LIGNE_MILIEU;
    }
    if (stepdeplacement) {
      switch (etat) {
    
      case LIGNE_MILIEU:
        if (nbChambre >= 5) {
          tourner(180, 0.15);
          tempsDebut = millis(); 
          etat = DEMI_TOUR_FINAL;
        }
        else if (getLineLeft_L() || getLineRight_R()) {
          if (getLineLeft_L()) {
            coteChambre = -1;
          } 
          
          if (getLineRight_R()) {
            coteChambre = 1;
          }
          driveDistance(16, 0.15);   // on lance l'avance jusqu'au centre de l'intersection
          etat = AVANCER_INTERSECTION;
        }
        else {
          followLine(0.20);
        }
        break;
      case AVANCER_INTERSECTION:
        driveDistance(0, 0.15);   // on continue l'avance
        if (endMoving()) {
          tourner(coteChambre * 90, 0.15);   // on lance le virage
          etat = TOURNER_VERS_CHAMBRE;
        }
        break;

      case TOURNER_VERS_CHAMBRE:
        tourner(0, 0);   // on continue le virage

        if (endMoving()) { 
          tempsDebut = millis();
          followLine (0.15);   
        }
        if (millis() - tempsDebut >= 1500) { 
          stop();
          etat = AVANCER_INTERACTION;
        }
        break;

      case AVANCER_INTERACTION:
         if (endMoving()) { 
          interactionsControl(true);
          etat = PROGRAMME_INTERACTION;
         }
        break;
        

 //Il faut changer du code quand le fichier interaction serait fonctionnel, enlever tourner(180, 25), car il tournera dans l'autre code
      case PROGRAMME_INTERACTION:
        interactionsControl();
          if (endInteractions()) {
          tempsDebut = millis();
          etat = ATTENTE;
        } 
        break;

      case TOURNER_VERS_MILIEU:
        tourner(0, 0);
        followLine (0.15);
        if (millis() - tempsDebut >= 1500) {
          stop();
          etat = ATTENTE;
        }
        break;

     case ATTENTE:
      if (millis() - tempsDebut >= 1000) {
        tourner(coteChambre * 90, 0.15);
        tempsDebut = millis();
        etat = INTERSECTION;
       } 
        break;

      case INTERSECTION:
        if (endMoving()) {
          nbChambre = nbChambre + 1;
          resetSuiviLigne();
          etat = LIGNE_MILIEU;
        }
        break;

      case DEMI_TOUR_FINAL:
        tourner(0, 0);
        if (millis() - tempsDebut > 300 && endMoving()) {
        tempsDebut = millis();
        resetSuiviLigne(); 
        etat = RETOUR_DEPART;
      }
        break;

      case RETOUR_DEPART:
        followLine(0.25);
        if (millis() - tempsDebut > DUREE_RETOUR_MS) {
          stop();
          etat = FIN;
        }
        break;
  

      case FIN:
        stop();
        stepdeplacement = false;
        break;

}      }
}

bool enddeplacement() {
    return !stepdeplacement;
};

/*
//Test 
const char* nomsEtats[] = {
  "LIGNE_MILIEU", "AVANCER_INTERSECTION", "TOURNER_VERS_CHAMBRE",
 "PROGRAMME_INTERACTION", "ATTENTE","TOURNER_VERS_MILIEU", "DEMI_TOUR_FINAL",
  "RETOUR_DEPART", "FIN"
};



Etat dernierEtat = FIN;

void setup() {
  Serial.begin(9600);
  BoardInit();
  drivetrainInit();
  beep(1);
}


void loop() {
  if (getBumberRear()) {      // bumper arrière : démarre le parcours
    deplacement(true);
  }
  if (getBumberLeft()) {     // bumper avant : arrêt d'urgence
    stepdeplacement = false;
    stop();
  }

  deplacement();              // met à jour le parcours

  if (etat != dernierEtat) {  // affiche seulement quand l'état change
    Serial.println(nomsEtats[etat]);
    dernierEtat = etat;
  }

  delay(20);
}
*/