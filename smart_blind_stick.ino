/*
  =========================================================
   SMART BLIND STICK - ESP32 (multi-file project)
  =========================================================
  Files in this sketch:
   - config.h          : all pins & tunable settings (edit SOS_PHONE_NUMBER here)
   - globals.h/.cpp     : shared serial ports & GPS object
   - sensors.h/.cpp      : HC-SR04 + both IR sensors
   - alerts.h/.cpp        : obstacle buzzer/vibration + dedicated SOS alarm buzzer
   - gps_module.h/.cpp     : NEO-6M GPS reading
   - gsm_module.h/.cpp      : SIM800L SMS sending
   - sos_handler.h/.cpp      : SOS button press-and-hold logic

  Library required:
   - TinyGPS++  (Arduino Library Manager -> search "TinyGPSPlus")

  Power switch is a hardware inline switch on the battery line - no GPIO
  or code needed for it.
  =========================================================
*/

#include "config.h"
#include "globals.h"
#include "sensors.h"
#include "alerts.h"
#include "gps_module.h"
#include "gsm_module.h"
#include "sos_handler.h"

void setup() {
  Serial.begin(115200);

  initSensors();
  initAlerts();
  initGPS();
  initGSM();
  initSOS();

  Serial.println("Smart Blind Stick Ready.");
}

void loop() {
  // 1. Front obstacle - HC-SR04
  long distance = readUltrasonicCM();
  obstacleAlert(distance);

  // 2. Bottom IR - pothole / step-down detection
  if (isPotholeDetected()) {
    hazardBeep(3, 100); // 3 short sharp beeps = ground hazard
  }

  // 3. Side IR - vehicle / person approaching
  if (isSideHazardDetected()) {
    hazardBeep(2, 150); // 2 medium beeps = side hazard
  }

  // 4. SOS button - press & hold -> on-stick alarm + SMS to owner with GPS
  handleSOSButton();

  // 5. Keep GPS data flowing
  updateGPS();

  delay(50);
}
