#include <Arduino.h>
#include <LibRobus.h>
#include <door.h>
#include <Drivetrain.h>

uint16_t ir_distance_0;
uint16_t ir_distance_2;
uint16_t ir_distance_3;

void setup() { 
  Serial.begin(9600);
  BoardInit();
  doorInit();
  drivetrainInit();

  beep(3);
  delay(200);  
}

// Boucle du robot
void loop() {
    ir_distance_0 = ROBUS_ReadIR(0);
    ir_distance_2 = ROBUS_ReadIR(2);
    ir_distance_3 = ROBUS_ReadIR(3);

    Serial.println("   0:   ");
    Serial.print(ir_distance_0);
    Serial.print("    2:   ");
    Serial.print(ir_distance_2);
    Serial.print("      3: ");
    Serial.print(ir_distance_3);
    delay(100);

}