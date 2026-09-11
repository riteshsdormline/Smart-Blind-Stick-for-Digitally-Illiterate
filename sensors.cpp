#include <Arduino.h>
#include "sensors.h"
#include "config.h"

void initSensors() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_BOTTOM_PIN, INPUT);
  pinMode(IR_SIDE_PIN, INPUT);
}

long readUltrasonicCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout ~5m range
  if (duration == 0) return -1;                    // no echo / out of range
  return duration * 0.0343 / 2;                     // convert to cm
}

bool isPotholeDetected() {
  // Typical IR obstacle module: LOW = surface detected in range, HIGH = nothing detected (hole/step)
  return digitalRead(IR_BOTTOM_PIN) == HIGH;
}

bool isSideHazardDetected() {
  return digitalRead(IR_SIDE_PIN) == LOW; // object detected within IR range
}
