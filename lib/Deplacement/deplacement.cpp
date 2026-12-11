#include <Arduino.h>
#include <LibRobus.h>
#include <Drivetrain.h>
#include <DriveCommands.h>   
#include <Interactions.h>
#include <LCD.h>

int nbChambre = 0;
int Chambrevisite = 5;  //Pour aller à moins ou plus de chambres
int coteChambre = 0;   // -1 = gauche, +1 = droite
bool stepdeplacement;
unsigned long perteLigneDebut = 0;
extern float I;
extern float last_time;
extern float last_error;
bool choix = true;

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
  RETOUR_VERS_MILIEU,
  AJUSTEMENT_MILIEU,
  INTERSECTION,
  DEMI_TOUR_FINAL,
  RETOUR_DEPART,
  // TOURNER_60, //Si le robot perd la ligne 
  //TOURNER_120,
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
        if (nbChambre >= Chambrevisite) {
          tourner(180, 0.15);
          etat = DEMI_TOUR_FINAL;
        }
        else if (getLineLeft_L() || getLineRight_R()) {
          if (getLineLeft_L()) {
            coteChambre = -1;
          } 
          
          if (getLineRight_R()) {
            coteChambre = 1;
          }
          driveDistance(14, 0.15);   // Car le suiveur de ligne détecte les lignes avant que le robot soit en position de tourner
          etat = AVANCER_INTERSECTION;
          }
        else {
          followLine(0.20);
          /* if (!getLineLeft() && !getLineMid() && !getLineRight()){
             stop();
             tourner(60, 0.15);
            etat = TOURNER_60;
           } */
        }
        break;

      case AVANCER_INTERSECTION:
        driveDistance(0, 0);   
        if (endMoving()) {
          tourner(coteChambre * 90, 0.15);   // Virage à droite ou a gauche
          etat = TOURNER_VERS_CHAMBRE;
        }
        break;

      case TOURNER_VERS_CHAMBRE:
        tourner(0, 0);   
        if (endMoving()) { 
          etat = AVANCER_INTERACTION;
        }
        break;

      case AVANCER_INTERACTION:
          if (getLineLeft_L() && getLineRight_R()) { //Arrête lorsque 2 lignes sont détecté et lance interactions
          stop();
          delay(20); //Fix LCD
          interactionsControl(true);
          etat = PROGRAMME_INTERACTION;
        }
          else {
            followLine(0.15);  }
        break;
        

 
      case PROGRAMME_INTERACTION: 
        interactionsControl();
          if (endInteractions()) {
          etat = RETOUR_VERS_MILIEU;
          clearLCD();
        } 
        break;


     case RETOUR_VERS_MILIEU:
      if (getLineLeft_L() && getLineRight_R()) {
        driveDistance(14, 0.05);
        etat = AJUSTEMENT_MILIEU;}
      else {
        followLine(0.15);
       }
      break;
 
      case AJUSTEMENT_MILIEU:
        driveDistance(0,0);
        if (endMoving()){
         tourner(coteChambre * 90, 0.15);
          etat = INTERSECTION;
        }
        break;

      case INTERSECTION:
        tourner(0,0);
        if (endMoving()) {
          nbChambre = nbChambre + 1;
          resetSuiviLigne();
          etat = LIGNE_MILIEU;
        }
      break;

      case DEMI_TOUR_FINAL:
        tourner(0, 0);
        if (endMoving()) {
        resetSuiviLigne(); 
        etat = RETOUR_DEPART;
      }
      break;

      case RETOUR_DEPART:
        followLine(0.25);
        if (getLineLeft_L() && getLineRight_R()) {
          stop();
          tourner(180, 0.15);
          etat = FIN;
        }
      break;
  

      case FIN:
      tourner();
      if (endMoving()) {
        stop();
        stepdeplacement = false;
        }
      break;
/*
      case TOURNER_60:
        tourner(0,0);
        if (getLineMid()) {
          stop();
          resetSuiviLigne();
          etat = LIGNE_MILIEU;
        }
        else if (endMoving()) {
          tourner(-120,0.15);
          etat = TOURNER_120;
        }
      break;

      case TOURNER_120:
        tourner(0,0);
        if (getLineMid()) {
          stop();
          resetSuiviLigne();
          etat = LIGNE_MILIEU;
        }
        else if (endMoving()) {
          stop();
          etat = FIN;   // ligne introuvable
        }
        break; */

}      }
}

bool enddeplacement() {
    return !stepdeplacement;
};

bool etatdeplacement(){
  if (etat == PROGRAMME_INTERACTION){
    choix = false;
    return choix;
  }
  else{
    choix = true;
    return choix;
  }
}

