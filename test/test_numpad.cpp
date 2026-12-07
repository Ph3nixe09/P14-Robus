#include <Arduino.h>
#include <numpad.h>
#include <LCD.h>
#include <Drivetrain.h>


char age[3];
int agelen = 0;

void setup(){
  Serial.begin(9600);
  startLCD();
  drivetrainInit();
}

void loop() {
  char key = getNumpad();
  
  if (key) { // Une touche a été peser 
    Serial.println(key);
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
  }
}
                  
    // La touche est stockée dans key
    // Changer l'état de la commande