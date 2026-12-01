/* --- VoltageReader.cpp --- */

/* ------------------------------------------
author: Tyler
date: 11/26/2026
------------------------------------------ */

#include "VoltageReader.h"

VoltageReader::VoltageReader() {
    // Constructor
}

VoltageReader::~VoltageReader() {
    // Destructor
}

float VoltageReader::readVoltage() {
    if (scheduler.hasWaited(5000, signalWaitTime)) {
        signalWaitTime = millis();
        float avgVoltage = (currentVoltage / counter) * 1.02;
        counter = 0;
        currentVoltage = 0;
        Serial.print("Voltage: ");
        Serial.println(avgVoltage, 2);
        return avgVoltage;
    }
    int Vin = analogRead(A0);
    counter = counter + 1;
    currentVoltage = currentVoltage + (Vin * (5.0 / 1023.0));

    return -1;
}

ACTION VoltageReader::getChargingAction() {
    if (scheduler.hasWaited(5000, signalWaitTime)) {
        signalWaitTime = millis();
        float avgVoltage = (currentVoltage / counter) * 1.02;
        counter = 0;
        currentVoltage = 0;
        Serial.print("Voltage: ");
        Serial.println(avgVoltage, 2);

        if (avgVoltage >= 3.5f) {
            voltageAction = DISABLE_CHARGING;
            Serial.println("Charging Disabled");
        }
        else {
            voltageAction = ENABLE_CHARGING;
            Serial.println("Charging Enabled");
        }
    }
    return voltageAction;
}
