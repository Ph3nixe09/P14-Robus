#ifndef DOOR_H
#define DOOR_H

#include <Arduino.h>
#include <LibRobus.h>

// Initialise les servomoteurs des portes (à appeler dans setup() après BoardInit())
void doorInit();

// Ouvre les portes
void doorOpen();

// Ferme les portes
void doorClose();

// Désactive les deux servomoteurs pour économiser l'énergie
void doorOff();

// Retourne true lorsque le mouvement de la porte est terminé
bool endDoor();

// Retourne true lorsque le mouvement de la porte est terminé
void door(int action = 0);

#endif