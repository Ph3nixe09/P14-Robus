#include <Arduino.h>
#include <rfid2.h>
#include <Drivetrain.h>
#include <LibRobus.h>

void setup(){
  Serial.begin(9600);
  Serial.println("1");
  BoardInit();
  Serial.println("2");
  rfidInit();
}

void loop() {
    if (cardPresent()) {
        Serial.println(ReadRFID());
    }
}
                  
    // La touche est stockée dans key
    // Changer l'état de la commande