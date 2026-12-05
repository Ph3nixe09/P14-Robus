#include <LibRobus.h>
#include <Arduino.h>
#include <OneWire.h> 
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 2
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void ThermoInit(){
    sensors.begin();
}

//temp. corps humain environ 36degre
float ThermoReading(){
    sensors.requestTemperatures();
    delay(1000);
    float valueTemp;
    Serial.println(sensors.getTempCByIndex(0));
    valueTemp=sensors.getTempCByIndex(0);
    return valueTemp; 
}