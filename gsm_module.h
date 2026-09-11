#ifndef GSM_MODULE_H
#define GSM_MODULE_H

#include <Arduino.h>

void initGSM();

// Sends an SMS with the given text to `number` via SIM800L (AT commands)
void sendSMS(const char* number, const String &message);

#endif
