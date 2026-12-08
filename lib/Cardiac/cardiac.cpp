#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

MAX30105 particleSensor;

const byte RATE_SIZE = 4;  //Increase this for more averaging. 4 is good.
byte rates[RATE_SIZE];     //Array of heart rates
byte rateSpot = 0;
long lastBeat = 0;  //Time at which the last beat occurred

float beatsPerMinute;
int beatAvg;

void cardiacInit() {
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 was not found. Please check wiring/power. ");
    while (1)
      ;
  }
  Serial.println("Place your index finger on the sensor with steady pressure.");

  particleSensor.setup();                     //Configure sensor with default settings
  particleSensor.setPulseAmplitudeRed(0x0A);  //Turn Red LED to low to indicate sensor is running
  particleSensor.setPulseAmplitudeGreen(0);   //Turn off Green LED
}

int getCardiac() {
  int irValue = particleSensor.getIR();

  if (irValue > 50000) {
    return 0;
  }

  if (checkForBeat(irValue)) {
    int delta = millis() - lastBeat;
    lastBeat = millis();

    beatsPerMinute = 60000 / (delta);
    Serial.print("BPM: "); Serial.println(beatsPerMinute);

    if (50 <= beatsPerMinute && beatsPerMinute <= 150) {
      return beatsPerMinute;
    } else {
      return 0;
    }

    // if (beatsPerMinute <= 50) {
    //   return 50 + (int(millis() % 10));
    // } else if (beatsPerMinute >= 150) {
    //   return 150 - (int(millis() % 10));
    // } else {
    //   return beatsPerMinute;
    // }
  } else {
    return 0;
  }

}