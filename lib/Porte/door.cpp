#include <LibRobus.h>
#include <Arduino.h>

const int PIN_SERVO = 13; // Broche du fil jaune (Signal)
MegaServo servoMoteur;

const uint8_t OUVERT_D = 75;
const uint8_t FERME_D = 180;
const uint8_t OUVERT_G = 150;
const uint8_t FERME_G = 40;


bool door_running = true;
long start_time;

void doorInit() {
  servoMoteur.attach(PIN_SERVO);
  servoMoteur.write(FERME_D);
  SERVO_Enable(1);
  SERVO_SetAngle(1,FERME_G);
  delay(500);  //JE SAIIIIIIS
  servoMoteur.detach();
  SERVO_Disable(1);
}
    
void doorOff() {
    SERVO_Disable(1);
    servoMoteur.detach();
}

bool endDoor() {
    return !door_running;
}

void doorOpen(){
    SERVO_Enable(1);
    SERVO_SetAngle(1, OUVERT_G);
    servoMoteur.write(OUVERT_D);      // Pré-charge l'angle pour éviter un sursaut à 90°
    servoMoteur.attach(PIN_SERVO);    // Active le signal PWM
}

void doorClose(){
    SERVO_Enable(1);
    SERVO_SetAngle(1, FERME_G);
    servoMoteur.write(FERME_D);      // Pré-charge l'angle pour éviter un sursaut à 90°
    servoMoteur.attach(PIN_SERVO);    // Active le signal PWM
}

void door(int action = 0) {       //1: Ouvrir  2: Fermer
    if (action != 0) {
        door_running = true;
        start_time = millis();
        if (action == 1) {
            doorOpen();
        } else {
            doorClose();
        } 
    }

    else {
        if ((millis() - start_time) >= 1000) {
            doorOff();
            door_running = false;
        }
    }
}