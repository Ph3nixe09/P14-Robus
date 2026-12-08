#include <Arduino.h>
#include <LibRobus.h>
#include <door.h>
void setup() {
  Serial.begin(9600);
  BoardInit();
}

void loop() {
  doorOff();
  Serial.println("Gauche_L (A4, seuil 700): ");
  Serial.println(analogRead(A4 ));
  Serial.println("Droite_R (A5, seuil 700): ");
  Serial.println(analogRead(A5 ));
  delay(1000);
}