#include <Arduino.h>
#include "alerts.h"
#include "config.h"

void initAlerts() {
  pinMode(OBSTACLE_BUZZER_PIN, OUTPUT);
  pinMode(SOS_BUZZER_PIN, OUTPUT);
  pinMode(VIBRATOR_PIN, OUTPUT);
  digitalWrite(OBSTACLE_BUZZER_PIN, LOW);
  digitalWrite(SOS_BUZZER_PIN, LOW);
  digitalWrite(VIBRATOR_PIN, LOW);
}

void obstacleAlert(long distanceCM) {
  if (distanceCM == -1) {
    clearObstacleAlert();
    return;
  }
  if (distanceCM < OBSTACLE_CLOSE_CM) {
    tone(OBSTACLE_BUZZER_PIN, 2000);        // continuous tone = very close
    digitalWrite(VIBRATOR_PIN, HIGH);
  } else if (distanceCM < OBSTACLE_DISTANCE_CM) {
    int beepDelay = map(distanceCM, OBSTACLE_CLOSE_CM, OBSTACLE_DISTANCE_CM, 80, 400);
    tone(OBSTACLE_BUZZER_PIN, 1500, beepDelay); // faster beeps as it gets closer
    digitalWrite(VIBRATOR_PIN, LOW);
    delay(beepDelay);
  } else {
    clearObstacleAlert();
  }
}

void hazardBeep(int count, int gapMs) {
  for (int i = 0; i < count; i++) {
    tone(OBSTACLE_BUZZER_PIN, 2500, 80);
    delay(gapMs);
  }
}

void clearObstacleAlert() {
  noTone(OBSTACLE_BUZZER_PIN);
  digitalWrite(VIBRATOR_PIN, LOW);
}

void soundSOSAlarm() {
  unsigned long start = millis();
  while (millis() - start < SOS_ALARM_DURATION_MS) {
    tone(SOS_BUZZER_PIN, 3200, 300);
    digitalWrite(VIBRATOR_PIN, HIGH);
    delay(300);
    digitalWrite(VIBRATOR_PIN, LOW);
    delay(150);
  }
  noTone(SOS_BUZZER_PIN);
  digitalWrite(VIBRATOR_PIN, LOW);
}
