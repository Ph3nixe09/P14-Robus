#include <LibRobus.h>
#include <Arduino.h>


const uint8_t CENTER = 84;
const uint8_t CYLINDER_1 = 28; // Rouge, gauche
const uint8_t CYLINDER_2 = 138; // Bleu, droit

bool distributor_running = false;

long dist_start_time;
long dist_timer_duration;
int step = 0;
long close_start_time;
int end = 0;

// Fonction du bras qui vont être appeler
void distributorPill1() {
    SERVO_SetAngle(0, CYLINDER_1);
}

void distributorPill2() {
    SERVO_SetAngle(0, CYLINDER_2);
}

void distributorCenter() {
    SERVO_SetAngle(0, CENTER);
}

void servoInit() {
    SERVO_Enable(0); 
    distributorCenter();
    delay(500);  //JE SAIS MAIS SINON ON REVIENT JAMAIS DANS SETUP
    SERVO_Disable(0);
}
    
void servoOff() {
    if (end == 0) {
        close_start_time = millis();
        distributorCenter();
        end++;
    }

    else {
        if ((millis() - close_start_time) >= 500) {
            SERVO_Disable(0);
            distributor_running = false;
        }
    }
}

void distribute(int cylinder = 0) { // 1 gauche, 2 droit, seulement pour initialiser
    if (cylinder != 0) {
        SERVO_Enable(0);
        distributor_running = true;
        dist_start_time = millis();
        if (cylinder == 1) {
            distributorPill1();
        } else {
            distributorPill2();
        } 
        end = 0;
    }

    else {
        if ((millis() - dist_start_time) >= 500) {
            servoOff();
        }
    }
}

bool endDistributor() {
    return !distributor_running;
}