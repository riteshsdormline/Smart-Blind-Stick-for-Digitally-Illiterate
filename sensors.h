#ifndef SENSORS_H
#define SENSORS_H

void initSensors();

// Returns distance in cm, or -1 if out of range / no echo
long readUltrasonicCM();

// true when the ground sensor loses reflection (pothole / step-down ahead)
bool isPotholeDetected();

// true when the side IR sensor detects a vehicle / person nearby
bool isSideHazardDetected();

#endif
