/* --- VoltageReader.h --- */

/* ------------------------------------------
Author: Tyler
Date: 11/26/2026
------------------------------------------ */

#ifndef VoltageReader_H
#define VoltageReader_H
#include <Arduino.h>
#include "ActionEnum.h"
#include <Scheduler.h>

class VoltageReader {
public:
    VoltageReader();
    ~VoltageReader();
    float readVoltage();
    ACTION getChargingAction();

private:
    Scheduler scheduler;
    unsigned long signalWaitTime = 0;
    float currentVoltage = 0;
    int counter = 0;
    ACTION voltageAction = NOTHING;
};

#endif // VoltageReader_H
