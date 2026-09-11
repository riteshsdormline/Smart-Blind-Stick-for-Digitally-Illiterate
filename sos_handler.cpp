#include <Arduino.h>
#include "sos_handler.h"
#include "config.h"
#include "alerts.h"
#include "gps_module.h"
#include "gsm_module.h"

static unsigned long sosPressStart = 0;
static bool sosButtonHeld = false;
static bool sosSent = false;

void initSOS() {
  pinMode(SOS_BUTTON_PIN, INPUT_PULLUP);
}

static void triggerSOS() {
  Serial.println("SOS Triggered!");

  // 1. Loud on-stick alarm - alerts anyone nearby (owner/caretaker/bystanders)
  //    that the user needs help, right away, without waiting on the network.
  soundSOSAlarm();

  // 2. Build the location message and send it to the remote owner's phone.
  String message;
  String mapsLink;
  if (getLocationLink(mapsLink)) {
    message = "SOS! Blind stick user needs help. Location: " + mapsLink;
  } else {
    message = "SOS! Blind stick user needs help. GPS location unavailable.";
  }
  sendSMS(SOS_PHONE_NUMBER, message);

  Serial.println("SOS SMS sent to owner.");
}

void handleSOSButton() {
  if (digitalRead(SOS_BUTTON_PIN) == LOW) { // pressed (active low, pull-up)
    if (!sosButtonHeld) {
      sosButtonHeld = true;
      sosPressStart = millis();
      sosSent = false;
    } else if (!sosSent && millis() - sosPressStart >= SOS_HOLD_MS) {
      triggerSOS();
      sosSent = true;
    }
  } else {
    sosButtonHeld = false;
  }
}
