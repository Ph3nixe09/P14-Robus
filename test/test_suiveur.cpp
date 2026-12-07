#include <Arduino.h>
#include <LibRobus.h>

void setup() {
  Serial.begin(9600);
  BoardInit();
}

void loop() {
  Serial.print("Gauche_L (A8, seuil 700): ");
  Serial.print(analogRead(A1 ));
  Serial.print("    Droite_R (A0, seuil 700): ");
  Serial.println(analogRead(A8));
  delay(300);
}