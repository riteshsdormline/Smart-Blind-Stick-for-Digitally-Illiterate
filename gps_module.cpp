#include "gps_module.h"
#include "globals.h"
#include "config.h"

void initGPS() {
  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
}

void updateGPS() {
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }
}

bool getLocationLink(String &out) {
  if (!gps.location.isValid()) {
    return false;
  }
  out = "https://maps.google.com/?q=" +
        String(gps.location.lat(), 6) + "," +
        String(gps.location.lng(), 6);
  return true;
}
