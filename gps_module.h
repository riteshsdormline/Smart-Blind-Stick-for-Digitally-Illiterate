#ifndef GPS_MODULE_H
#define GPS_MODULE_H

#include <Arduino.h>

void initGPS();

// Call every loop() to keep the GPS parser fed
void updateGPS();

// Fills `out` with a Google Maps link if a valid fix exists.
// Returns true if a valid location was available.
bool getLocationLink(String &out);

#endif
