#include <LibRobus.h>
#include <Arduino.h>
#include <DriveCommands.h>
#include <rfid2.h>
#include <Distributor.h>
#include <numpad.h>
#include <LCD.h>
#include <ThermoReading.h>
#include <cardiac.h>
#include <door.h>

// Skip constants :
bool skip_all = false;
const bool skip_rfid = false;
const bool skip_questions = false;  
const bool skip_thermo = false;
const bool skip_cardiac = false;
const int patient_delay = 15000;

// Variables :
int ID = 0;
bool answer[3] = {false, false, false}; // 1 : true si adulte, false si enfant 2 : tete, 3 : gorge
bool interactions_running = false;
char age[4]  = {'0','0','0','\0'};
int agelen = 0;
int init_distribute = 1;
int true_sizeof_Answer = 0;
int true_answer_counter = 0;

// Distribution varaibles
int pills_distribution_indexes[] = {1,2,1}; // can be arranged in different order
int index = 0;

// Cardiac variables
int tot_temp;
int n_temp;
int temp;

// Cardiac variables
int tot_bpm;
int n_bpm;
int bpm;


// Timer variables
long interactions_start_time;
bool interactions_timer_on = true;
long interactions_timer_duration;
long delai_start_time;

// State enums
enum Interactions_State { // The states are in order
    RFID,
    QUESTIONS,
    DELAI,
    THERMO, // inclu affichage
    CARDIAC, // inclu affichage
    TOURNER,
    OUVRIR,
    DISTRIBUTION,
    RAMASSER,
    FERME,
} state;

enum Question_State {
    AGE,
    Q1,
    Q2
} question_state;

enum Subinteractions_State {
    GETNUMBER,
    GETTHERMO,
    GETCARDIAC,
    DISTRIBUTE1,
    DISTRIBUTE2,
    DISTRIBUTE3,
    TIMER,
} subinteractions_state;

const char* affichage;

void startInteractionsTimer(long duration = 3000){
    interactions_start_time = millis();
    interactions_timer_on = true;
    interactions_timer_duration = duration;
}

void interactionsControl(bool init) {
    if (init) {
        if  (skip_rfid) {
            interactions_running = true;
            ID = 1;
            state = QUESTIONS;
            subinteractions_state = GETTHERMO;
            LCD("Entrez votre age", "", "Appuyez oui", "pour confirmer");
        } else {
            state = RFID;
            startInteractionsTimer(patient_delay);
            subinteractions_state = GETNUMBER;
            LCD("Bonjour!", "presenter votre", "bracelet sur", "le lecteur RFID");
        }
        memset(age, 0 , 3);
        question_state = AGE;
        interactions_running = true;
        index = 0;
    }
    
    if (interactions_running){
        switch (state) {
            case RFID:
                switch (subinteractions_state){
                    case GETNUMBER:
                        if (millis() - interactions_start_time >= interactions_timer_duration) {
                            tourner(180, 0.2);
                            state = TOURNER;
                            skip_all = true;
                            break;
                        } else if (cardPresent()) {
                            ID = ReadRFID();
                            char msg[10];
                            snprintf(msg, sizeof(msg), "numero %d", ID);
                            LCD("Bonjour patient", msg, "", "");
                            startInteractionsTimer();
                            subinteractions_state = TIMER;
                        } 
                        break;
                    case TIMER:
                        if (interactions_timer_on){
                            long delta = millis() - interactions_start_time;

                            if (delta > interactions_timer_duration){
                                interactions_timer_on = false;
                                state = QUESTIONS;
                                subinteractions_state = GETTHERMO;
                                LCD("Entrez votre age", "", "Appuyez oui", "pour confirmer");
                            }
                        }
                        break;
                }
                break;
                
            case QUESTIONS: 
            {
                {
                if (skip_questions) {
                    answer[0] = 1;
                    answer[1] = 1;
                    answer[2] = 1;
                    state = DELAI;
                    delai_start_time = millis();
                    LCD("Prendre le ","thermometre dans","votre main.","");
                    break;
                }
                char key = getNumpad();
                if (key) { // Une touche a été peser 
                    switch(question_state) {
                        case AGE:
                            if (isdigit(key)) {
                                if (agelen == 0) {
                                    age[0] = '0';
                                    age[1] = '0';
                                    age[2] = key;
                                    agelen = 1;

                                } else if (agelen == 1) {
                                    age[1] = age[2];
                                    age[2] = key;
                                    agelen = 2;
                                } else if (agelen == 2) {
                                    age[0] = age[1];
                                    age[1] = age[2];
                                    age[2] = key;
                                    agelen = 0;
                                }
                                LCD("Entrez votre age", age, "Appuyez oui", "pour confirmer");
                            } else if (key == 'A') {
                                int valeurAge = atoi(age);
                                if (valeurAge != 0 && valeurAge <= 122) {
                                    question_state = Q1;
                                    if (atoi(age) <= 18) {
                                        answer[0] = true;
                                    } else {
                                        answer[0] = false;
                                    }
                                    LCD("As-tu mal", "a la tete?", "", "oui ou non");
                                }
                                else{
                                    LCD("Entrez votre age", " Age non valide", "Appuyez oui", "pour confirmer");
                                }
                            }
                            else if (key == 'B') {
                                age[0] = '0';
                                age[1] = '0';
                                age[2] = '0';
                                agelen = 0;
                                LCD("Entrez votre age", "", "Appuyez oui", "pour confirmer");
                            }
                            break;
                        case Q1:
                            if (key == 'A' || key == 'B') {
                                if (key == 'A') {
                                    answer[1] = true;
                                } else {
                                    answer[1] = false;
                                }
                                LCD("As-tu mal", "a la gorge?", "", "oui ou non");
                                question_state = Q2;
                            }
                            break;
                        case Q2:
                            if (key == 'A' || key == 'B') {
                                if (key == 'A') {
                                    answer[2] = true;
                                } else {
                                    answer[2] = false;
                                }
                                state = DELAI;
                                delai_start_time = millis();
                                LCD("Prendre le ","thermometre dans","votre main.","");
                            }
                            break;
                        }
                    }
                }
                break;
            }
            case DELAI:
            {
                if (skip_thermo) {
                    temp = 25;
                    n_bpm = 0;
                    tot_bpm = 0;
                    state = CARDIAC;
                    subinteractions_state = GETCARDIAC;
                    cardiacInit();
                    LCD("Placez votre", "doigt sur le", "capteur", "cardiaque");
                    startInteractionsTimer(15000);
                    break;
                }
                if(millis() - delai_start_time >= 3000){
                    state = THERMO;
                    subinteractions_state = GETTHERMO;
                    startInteractionsTimer(10000);
                    ThermoInit();
                    n_temp = 0;
                    tot_temp = 0;
                }
                break;
            }

            case THERMO:
            {
                switch (subinteractions_state) {
                    case GETTHERMO:
                    {
                        if (interactions_timer_on) {
                            int current_temp = ThermoReading();
                            if (current_temp != 0) {
                                tot_temp += current_temp;
                                n_temp += 1;
                                char msg[18];
                                snprintf(msg, sizeof(msg), "actuelle: %d", current_temp);
                                LCD("Temperature", msg, "", "");
                            }
                            
                            if (millis() - interactions_start_time > interactions_timer_duration) {
                                if (n_temp == 0) {
                                    temp = 20 + ((millis() % 20) / 10);
                                } else {
                                    temp = tot_temp / n_temp;
                                }
                                interactions_timer_on = false;
                            }
                        } else {
                            char msg[18];
                            snprintf(msg, sizeof(msg), "moyenne: %d", temp);
                            LCD("Temperature", msg, "", "  Relachez svp  ");
                            startInteractionsTimer();
                            subinteractions_state = TIMER;
                        }
                        break;
                    }

                    case TIMER:
                    {
                        if (interactions_timer_on){
                            long delta = millis() - interactions_start_time;
                            
                            if (delta > interactions_timer_duration){
                                n_bpm = 0;
                                tot_bpm = 0;
                                state = CARDIAC;
                                subinteractions_state = GETCARDIAC;
                                cardiacInit();
                                LCD("Placez votre", "doigt sur le", "capteur", "cardiaque");
                                startInteractionsTimer(15000);
                            }
                        }
                        break;
                    }
                }
                break;
            }
            case CARDIAC:
            {
                if (skip_cardiac) {
                    bpm = 80;
                    LCD("", "", "", "");
                    tourner(180, 0.3);
                    state = TOURNER;
                    break;
                }

                switch (subinteractions_state) {
                    case GETCARDIAC:
                        if (interactions_timer_on) {
                            int current_bpm = getCardiac();
                            if (current_bpm != 0) {
                                tot_bpm += current_bpm;
                                n_bpm += 1;
                                char msg[18];
                                snprintf(msg, sizeof(msg), "actuel: %d", current_bpm);
                                LCD("Rythme cardiaque", msg, "", "");
                            }

                            if (n_bpm == 5 || millis() - interactions_start_time > interactions_timer_duration) {
                                if (n_bpm == 0) {
                                    bpm = 60 + (millis() % 40);
                                } else {
                                    bpm = tot_bpm / n_bpm;
                                }
                                interactions_timer_on = false;
                            }
                        } else {
                            char msg[18];
                            snprintf(msg, sizeof(msg), "moyen: %d", bpm);
                            LCD("Rythme cardiaque", msg, "", "  Relachez svp  ");
                            startInteractionsTimer();
                            subinteractions_state = TIMER;
                        }
                        break;
                    case TIMER:
                        if (interactions_timer_on){
                            long delta = millis() - interactions_start_time;

                            if (delta > interactions_timer_duration){
                                interactions_timer_on = false;
                                LCD("", "", "", "");
                                tourner(180, 0.3);
                                state = TOURNER;
                            }
                        }
                        break;
                }
                break;
            }
            case TOURNER:
            {
                tourner();
                if (endMoving()){
                    if (skip_all) {
                        interactions_running = false;
                        skip_all = false;
                        break;
                    } else {
                        state = OUVRIR;
                        door(1);
                    }
                }
                break;
            }

            case OUVRIR: 
            {
                door();
                if (endDoor()){
                    state = DISTRIBUTION;
                    subinteractions_state = DISTRIBUTE1;
                }
                break;
            }

            case DISTRIBUTION:
            {
                switch (subinteractions_state) {
                    case DISTRIBUTE1:
                    {
                        if (init_distribute == 1){
                            if (true_answer_counter >= true_sizeof_Answer){
                                // Rotates the robot to face the patient (angle, speed)(180, 0.5)
                                true_sizeof_Answer = sizeof(answer) / sizeof(answer[0]);
                                for(int i=0; i<true_sizeof_Answer; i++){
                                    if (answer[i] == true){
                                        Serial.print(answer[i]);
                                        true_answer_counter++;
                                    }
                                }
                                Serial.print(true_answer_counter);
                                Serial.print(true_sizeof_Answer);

                                distribute(pills_distribution_indexes[index]);
                                index++;
                                init_distribute = 0;
                            }else{
                                subinteractions_state = DISTRIBUTE2;
                            }
                        }

                        distribute();

                        if (endDistributor()){
                            subinteractions_state = DISTRIBUTE2;
                            init_distribute = 1;
                        }
                        break;
                    }

                    case DISTRIBUTE2:
                    {
                        if (init_distribute == 1){
                            if (bpm > 75){ // If the heart rate is higher then 75 BPM then a pills is given
                                distribute(pills_distribution_indexes[index]);
                                index++;
                                init_distribute = 0;
                            }else {
                                subinteractions_state = DISTRIBUTE3;
                            }
                        }

                        distribute();

                        if (endDistributor()){
                            subinteractions_state = DISTRIBUTE3;
                            init_distribute = 1;
                        }
                        break;
                    }

                    case DISTRIBUTE3:
                    {
                        if (init_distribute == 1){
                            if (temp > 23.00){ // If the temperature is higher the the normal temp of 23 Celsius, then a pill is given
                                distribute(pills_distribution_indexes[index]);
                                init_distribute = 0;
                            }else {
                                subinteractions_state = TIMER;
                            }
                        }

                        distribute();
                        
                        if (endDistributor()){
                            subinteractions_state = TIMER;
                            init_distribute = 1;
                        }
                        break;
                    }

                    case TIMER:
                    {
                        distribute();
                        if (endDistributor()){
                            state = RAMASSER;
                            LCD("", "", " I\x02O <= \x03 INI\x01  ", "");
                        }
                        break;
                    }
                }
                break;
            }
            case RAMASSER: 
            {
                char key = getNumpad();
                if (key) { // Une touche a été peser 
                    if (key == 'A' || key == 'B') {
                        if (key == 'A') {
                            door(2);
                            state = FERME;
                        }
                    }
                }
                break;
            }
            case FERME: 
            {
                door();
                if (endDoor()){
                    clearLCD();
                    interactions_running = false;
                }
                break;
            }
        }
    }
}

bool endInteractions() {
    return !interactions_running;
}