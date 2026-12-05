#include <LibRobus.h>
#include <Arduino.h>
#include <DriveCommands.h>
#include <rfid2.h>
#include <Distributor.h>
#include <numpad.h>
#include <LCD.h>
#include <ThermoReading.h>
// Note : There is still some header files to add here

/*
    1. RFID : Returns the index of the patient
    2. Cardiac : Returns the patient's BPM
    3. Thermo : Returns the temperature of the patient
    4. Question : Returns a list of answers
    5. 180° Rotation (Might get included in Pills file)
    6. Pills : (To be determined by the time left) Depending on the answer and data collected, distribute different color tokens / pills
    */

// Variables :
int ID = 0;
int BPM = 0; // Beats per minute
float temperature = 0; // In Celsius 
bool answer[3] = {false, false, false}; // 1 : true si adulte, false si enfant 2 : tete, 3 : gorge
bool interactions_running = false;
char age[3]  = {""};
int agelen = 0;

// Timer variables
long interactions_start_time;
bool interactions_timer_on = true;
long interactions_timer_duration;

enum Interactions_State { // The states are in order
    RFID,
    QUESTIONS,
    THERMO, // inclu affichage
    CARDIAC, // inclu affichage
    CALCUL,
    TOURNER,
    DISTRIBUTION,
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
    TIMER,
} subinteractions_state;

const char* affichage;

const char* questions[] {
    "Oui:A/ Non:B"
    "Quel âge as-tu?",
    "Mal à la tête?",
    "Mal à la gorge?",
} ;


void startInteractionsTimer(long duration = 5000){
    interactions_start_time = millis();
    interactions_timer_on = true;
    interactions_timer_duration = duration;
}

void interactionsControl(bool init = false){
    if (init){
        memset(age, 0 , 3);
        state = RFID;
        question_state = AGE;
        subinteractions_state = GETNUMBER;
        interactions_running = true;
        LCD("Bonjour!", "presenter votre", "bracelet sur", "le lecteur RFID");
    }

    if (interactions_running){
        switch (state) {
            case RFID:
                switch (subinteractions_state){
                    case GETNUMBER:
                        // if (cardPresent()){
                        if (true) {
                            ID = 1;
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
                                subinteractions_state = GETNUMBER;
                                LCD("Entrez votre age", "", "Appuyez oui si", "pour confirmer");
                            }
                        }
                        break;
                }
                break;
            case QUESTIONS:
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
                                LCD("", "", "", "");
                                Serial.print("Adulte: "); Serial.println(answer[0]);
                                Serial.print("Tete: "); Serial.println(answer[1]);
                                Serial.print("Gorge: "); Serial.println(answer[2]);
                                state = THERMO;
                            }
                        break;
                    }
                }
                break;
            case THERMO:
                long delta_thermo = millis() - interactions_start_time;
                startInteractionsTimer(10000); // À testé
                switch (subinteractions_state){
                    case GETTHERMO:
                        ThermoInit();
                        temperature = ThermoReading();
                        affichage = "Température : " + uint8_t(temperature);
                        subinteractions_state = TIMER;
                        break;
                    case TIMER:
                        if (interactions_timer_on){
                            if (delta_thermo < interactions_timer_duration){
                                LCD(affichage, "", "", "");
                                subinteractions_state = GETTHERMO; // Renvoie à la prise de mesure pour ne pas obtenir qu'une seule valeur
                            }
                            else{
                                interactions_timer_on = false;
                                state = CARDIAC;
                                subinteractions_state = GETCARDIAC;
                            }
                        }
                        break;
                }
                break;
            case CARDIAC:
                break;
            case CALCUL:
                tourner(180, 0.3);
                state = TOURNER;
                break;
            case TOURNER:
                tourner();
                if (endMoving()){
                    state = DISTRIBUTION;
                }
                break;
            case DISTRIBUTION:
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
                }
                
                // To give red pills
                if (BPM > 100){ // If the heart rate is higher then 100 BPM then a RED pills is given
                    distribute(1); // Distribute a Red pill
                }
                // To give green pills
                if (temperature > 30.00){ // If the temperature is higher the the normal temp of 37 Celsius, then a GREEN pill is given
                    // Distribute a Blue and Red pill
                    distribute(1);
                    distribute(2);
                }
                
                if (endDistributor()){
                    state = CALCUL;
                    interactions_running = false;
                }
                break;
        }
    }
}