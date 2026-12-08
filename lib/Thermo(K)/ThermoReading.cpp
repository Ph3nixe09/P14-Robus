#include <LibRobus.h>
#include <Arduino.h>
#include <OneWire.h> 
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 11
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void ThermoInit(){
    sensors.begin();
}

//temp. corps humain environ 36degre
float ThermoReading(){
    sensors.requestTemperatures();
    float valueTemp = sensors.getTempCByIndex(0);
    Serial.print("Temp: "); Serial.println(valueTemp);
    if (15 <= valueTemp && valueTemp <= 40) {
        return valueTemp; 
    } else {
        return 0;
    }
}