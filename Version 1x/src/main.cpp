#include <Arduino.h>
#include <ButtonManager.h>
#include <AdaFruit.h>
#include <Scheduler.h>
#include <VoltageReader.h>

#include "ActionEnum.h"

ButtonManager button;
AdaFruit adaFruit;
Scheduler scheduler;
VoltageReader voltageReader;
ACTION buttonAction = NOTHING;
ACTION voltageAction = NOTHING;
bool isButtonBeingHeld = false;
unsigned long initWaitTime = 0;
bool Modify_1_flagSet = false;
bool Modify_2_flagSet = false;

int chargingEnablePin = 3;

void setup() {
  Serial.begin(9600);
  pinMode(chargingEnablePin, OUTPUT);
}

void loop() {
    buttonAction = button.determineAction();
    voltageAction = voltageReader.getChargingAction();
    delay(1);

    switch (buttonAction) {
        case NOTHING:
            adaFruit.fillStrip();
            break;
        case NEXT:
            if (!button.isPressed()) {
                adaFruit.nextColor();
            }
            break;
        case UNIQUE_MODIFIER:
            adaFruit.triggerModiferSignal(UNIQUE_MODIFIER);
            if (!button.isPressed()) {
                adaFruit.setUniqueModifier();
            }
            break;
        case BREATH_MODIFIER:
            adaFruit.triggerModiferSignal(BREATH_MODIFIER);
            if (!button.isPressed()) {
                adaFruit.setBreathModifier();
            }
            break;
        case STROBE_MODIFIER:
            adaFruit.triggerModiferSignal(STROBE_MODIFIER);
            if (!button.isPressed()) {
                adaFruit.setStrobeModifier();
            }
            break;
        case SHUTDOWN:
            adaFruit.shutDown();
            while(!button.isPressed()) {
                float voltage = voltageReader.readVoltage();
            }
            break;    
        default:
            break;
    }

    switch(voltageAction) {
        case ENABLE_CHARGING:
            digitalWrite(chargingEnablePin, HIGH);
            Serial.println("Charging Enabled");
            break;
        case DISABLE_CHARGING:
            digitalWrite(chargingEnablePin, LOW);
            Serial.println("Charging Disabled");
            break;
        default:
            break;
    }
}