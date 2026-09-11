#ifndef ALERTS_H
#define ALERTS_H

void initAlerts();

// Distance-proportional beeping on the everyday obstacle buzzer
void obstacleAlert(long distanceCM);

// Short beep pattern on the everyday obstacle buzzer (pothole / side hazard)
void hazardBeep(int count, int gapMs);

// Silences the everyday obstacle buzzer + vibrator
void clearObstacleAlert();

// Loud, sustained alarm on the DEDICATED SOS buzzer so people nearby
// (owner/caretaker if close by, or bystanders) know the user needs help.
// Runs for SOS_ALARM_DURATION_MS, non-blocking is not required since
// the SMS send already takes a few seconds.
void soundSOSAlarm();

#endif
