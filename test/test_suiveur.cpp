#include <Arduino.h>
#include <LibRobus.h>

void setup() {
  Serial.begin(9600);
  BoardInit();
}

void loop() {
  Serial.println("Gauche_L (A10, seuil 700): ");
  Serial.println(analogRead(A12 ));
  Serial.println("Droite_R (A11, seuil 700): ");
  Serial.println(analogRead(A11 ));
  delay(1000);
}