#include <LibRobus.h>
#include <Arduino.h>

const int PIN_SERVO = 12; // Broche du fil jaune (Signal)
MegaServo servoMoteur;

const uint8_t OUVERT_D = 150;
const uint8_t FERME_D = 0;
const uint8_t OUVERT_G = 150;
const uint8_t FERME_G = 0;


bool door_running = true;
long dist_timer_duration;

void doorInit() {
  servoMoteur.attach(PIN_SERVO);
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
    SERVO_SetAngle(1, OUVERT_D);
    servoMoteur.write(OUVERT_G);      // Pré-charge l'angle pour éviter un sursaut à 90°
    servoMoteur.attach(PIN_SERVO);    // Active le signal PWM
}

void door(int action = 0) {       //1: Ouvrir  2: Fermer
    if (action != 0) {
        distributor_running = true;
        dist_start_time = millis();
        if (action == 1) {
            distributorPill1();
        } else {
            distributorPill2();
        } 
    }

    else {
        if ((millis() - dist_start_time) >= 500) {
            distributor_running = false;
            doorOff();
        }
    }
}

}