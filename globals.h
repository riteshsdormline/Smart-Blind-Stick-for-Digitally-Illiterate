#ifndef GLOBALS_H
#define GLOBALS_H

#include <HardwareSerial.h>
#include <TinyGPS++.h>

// Shared serial ports and GPS parser used by gps_module and gsm_module.
// Defined once in globals.cpp, declared here so any file can use them.
extern HardwareSerial gpsSerial;
extern HardwareSerial gsmSerial;
extern TinyGPSPlus gps;

#endif
