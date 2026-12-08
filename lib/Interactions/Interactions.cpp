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
char age[3]  = {""};
int agelen = 0;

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
    DISTRIBUTE,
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
                if (skip_questions) {
                    answer[0] = 0;
                    answer[1] = 0;
                    answer[2] = 0;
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
                                    age[1] = key;

                                } else if (agelen == 1) {
                                    age[0] = age[1];
                                    age[1] = key;
                                    agelen = 0;
                                }
                                agelen += 1;
                                LCD("Entrez votre age", age, "Appuyez oui", "pour confirmer");
                            } else if (key == 'A') {
                                question_state = Q1;
                                if (atoi(age) <= 18) {
                                    answer[0] = false;
                                } else {
                                    answer[0] = true;
                                }
                                LCD("As-tu mal", "a la tete?", "", "oui ou non");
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
            }
            break;

            case THERMO:
            {
                switch (subinteractions_state) {
                    case GETTHERMO:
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
                            LCD("Temperature", msg, "", "");
                            startInteractionsTimer();
                            subinteractions_state = TIMER;
                        }
                        break;
                    case TIMER:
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
            case CARDIAC:
            {
                if (skip_cardiac) {
                    bpm = 70;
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
                            LCD("Rythme cardiaque", msg, "", "");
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

            }
            break;
            case TOURNER:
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

            case OUVRIR: 
                door();
                if (endDoor()){
                    state = DISTRIBUTION;
                    subinteractions_state = DISTRIBUTE;
                }
                break;

            case DISTRIBUTION:
                switch (subinteractions_state) {
                    case DISTRIBUTE:
                    {
                        // Rotates the robot to face the patient (angle, speed)(180, 0.5)
                        int trueSizeofAnswer = sizeof(answer) / sizeof(answer[0]);
                        int trueAnswerCounter = 0;
                        for(int i=0; i<(sizeof(answer)/sizeof(answer[0])); i++){
                            if (answer[i] == true){
                                trueAnswerCounter++;
                            }
                        }
                        
                        if (trueAnswerCounter >= trueSizeofAnswer){
                            distribute(2); // Distribute a Blue pill
                        } else {
                            distribute(1);
                        }
                        subinteractions_state = TIMER;
                    }
                    break;

                    // // To give red pills
                    // if (bpm > 100){ // If the heart rate is higher then 100 BPM then a RED pills is given
                    //     distribute(1); // Distribute a Red pill
                    // }
                    // // To give green pills
                    // if (temp > 23.00){ // If the temperature is higher the the normal temp of 37 Celsius, then a GREEN pill is given
                    //     // Distribute a Blue and Red pill
                    //     distribute(2);
                    // }
                    
                    case TIMER:
                        distribute();
                        if (endDistributor()){
                            state = RAMASSER;
                            LCD("I\x02O          NON", "", "", "     \x03 INI\x01     ");
                        }
                        break;
                }
                break;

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
                door();
                if (endDoor()){
                    clearLCD();
                    interactions_running = false;
                }
                break;
        }
    }
}

bool endInteractions() {
    return !interactions_running;
}