#include <LibRobus.h>
#include <Arduino.h>
#include <DriveCommands.h>
#include <rfid2.h>
#include <Distributor.h>
#include <numpad.h>
#include <LCD.h>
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
float temperature = 0; // In Celsius ?
bool answer[3] = {false, false, false};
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

int age;

const char* questions[] {
    "Oui:A/ Non:B"
    "Quel âge as-tu?",
    "Mal à la tête?",
    "Mal à la gorge?",
} ;
enum Subinteractions_State {
    GETNUMBER,
    GETTHERMO,
    TIMER,
};

Subinteractions_State subinteractions_state;

// These function are placebo function, they do nothing except fill the space before the real function get created
float Thermo(){}
int Cardiac(){}
bool Question1(){}
bool Question2(){}
bool Question3(){}

// These function are the ones that will actually be used
void dataExtraction(){
    ID = ReadRFID(); // True fonction
    BPM = Cardiac();
    temperature = Thermo();
    answer[0] = Question1();
    answer[1] = Question2();
    answer[2] = Question3();
}

/*void PillsOrganiser(bool answer[3], int BPM, int temperature){
    // Rotates the robot to face the patient (angle, speed)(180, 0.5)
    tourner(180, 0.5);

    // To give BLUE pills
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
    if (temperature > 37){ // If the temperature is higher the the normal temp of 37 Celsius, then a GREEN pill is given
        // Distribute a Blue and Red pill
        distribute(1);
        distribute(2);
    }
}*/

bool endInteractions(){
    return !interactions_running;
}

void startInteractionsTimer(long duration = 5000){
    interactions_start_time;
    interactions_timer_on = true;
    interactions_timer_duration = duration;
}

void interactionsControl(bool init = false){
    if (init){
        memset(age, 0 , 3);
        state = QUESTIONS;
        question_state = AGE;
        subinteractions_state = GETNUMBER;
        interactions_running = true;
    }

    if (interactions_running){
        switch (state) {
            case RFID:
                switch (subinteractions_state){
                    case GETNUMBER:
                        if (cardPresent()){
                            ID = ReadRFID();
                            affichage = "Salut patient " + ID;
                            subinteractions_state = TIMER;
                        }
                        break;
                    case TIMER:
                        startInteractionsTimer();
                        if (interactions_timer_on){
                            long delta = millis() - interactions_start_time;

                            if (delta < interactions_timer_duration){
                                LCD(affichage, "", "", questions[0]);
                            }
                            else{
                                interactions_timer_on = false;
                                state = AGE;
                                subinteractions_state = GETNUMBER;
                            }
                        }
                        break;
                }
                break;
            case QUESTIONS:
                char key = getNumpad();
                LCD("Entrez votre age", age, "Appuyez oui si", "Vous avez terminez");
                switch(question_state) {
                    case AGE:
                        if (key) { // Une touche a été peser 
                        if (isdigit(key)) {
                        if (agelen == 0) {
                            age[1] = key;

                        } else if (agelen == 1) {
                            age[0] = age[1];
                            age[1] = key;
                        }
                        LCD(age, "", "", "");
                        agelen += 1;
                        } else if (key == 'A' || agelen == 2) {
                            Serial.println(age);
                            agelen = 0;
                        }
                    }
                    
  

                        if (key) { // Une touche a été peser 
                            Serial.println(key);
                        
                            // La touche est stockée dans key
                            // Changer l'état de la commande
                        }
                    break;
                    case Q1:
                    break;
                    case Q2:
                    break;
                }
                break;
            case THERMO:
                switch (subinteractions_state)
                {
                    case GETTHERMO:
                        break;
                    case TIMER:
                        break;
                }
                break;
            case CARDIAC:
                break;
            case CALCUL:
                dataExtraction();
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