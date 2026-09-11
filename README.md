# Smart Blind Stick for Technically Challenged

This project is an ESP32-based smart walking stick designed to help visually impaired users navigate more safely. It combines obstacle detection, pothole/edge detection, GPS-based location sharing, and SOS alerts so a caregiver or family member can be informed quickly in an emergency.

This implementation is inspired by the project referenced in the GitHub repository Smart Blind Stick for Technically Challenged and extends it into a modular, multi-file Arduino/ESP32 design with cleaner hardware configuration and separate alert channels.

## Project goal

The main goal is to provide an affordable, easy-to-use assistive device that uses:

- ultrasonic sensing for front obstacles
- infrared sensing for ground hazards and side warnings
- audible and vibration feedback for the user
- GPS location tracking
- GSM SMS sending for emergency contact
- a dedicated SOS button and alarm for urgent help

This design is intended to support users who may not be comfortable with digital devices, so the interaction remains simple and mostly hardware-driven.

## Reference background

The original repository describes a low-cost smart cane for visually impaired users with obstacle detection, alerts, and real-time location tracking. It also references a related IEEE paper on smart blind-stick navigation for context.

Reference:

- IEEE paper: https://ieeexplore.ieee.org/document/11386629

## Features

- Front obstacle detection using HC-SR04 ultrasonic sensor
- Bottom IR sensing for potholes, edges, or step-down hazards
- Side IR sensing for approaching vehicles or nearby obstacles
- Separate everyday buzzer and emergency SOS buzzer
- Vibration motor feedback for stronger alerts
- GPS NEO-6M module to fetch latitude and longitude
- SIM800L GSM module to send SOS SMS with Google Maps link
- Press-and-hold SOS interaction to avoid accidental triggers

## Project structure

| File | Purpose |
|---|---|
| smart_blind_stick.ino | setup() and loop() entry point |
| config.h | Pin definitions, thresholds, and phone number |
| globals.h / globals.cpp | Shared GPS and GSM serial objects |
| sensors.h / sensors.cpp | Ultrasonic and IR sensor logic |
| alerts.h / alerts.cpp | Obstacle alerts and SOS buzzer behavior |
| gps_module.h / gps_module.cpp | GPS parsing and location link generation |
| gsm_module.h / gsm_module.cpp | GSM SMS sending logic |
| sos_handler.h / sos_handler.cpp | SOS button state handling |

## Arduino IDE setup

1. Keep the folder name and the .ino filename identical.
2. Open smart_blind_stick.ino in Arduino IDE.
3. Install the ESP32 board package from Boards Manager.
4. Install the TinyGPSPlus library.
5. Set the owner phone number in config.h.
6. Select the correct ESP32 board and COM port, then upload.

## Wiring summary

| Module | Pin | ESP32 GPIO |
|---|---|---|
| HC-SR04 TRIG | 5 | GPIO5 |
| HC-SR04 ECHO | 18 | GPIO18 via voltage divider |
| IR bottom sensor | 34 | GPIO34 |
| IR side sensor | 35 | GPIO35 |
| Obstacle buzzer | 25 | GPIO25 |
| SOS alarm buzzer | 14 | GPIO14 |
| Vibration motor | 26 | GPIO26 |
| SOS button | 27 | GPIO27 |
| GPS TX | 32 | GPIO32 |
| GPS RX | 33 | GPIO33 |
| GSM TX | 16 | GPIO16 |
| GSM RX | 17 | GPIO17 |

Important:

- SIM800L should be powered from a dedicated regulated supply capable of handling GSM bursts.
- The ultrasonic echo line should use a proper voltage divider because the sensor output is 5V and the ESP32 is 3.3V tolerant only with proper level shifting.

## Alert behavior

- Obstacle buzzer: activated for front obstacles, with faster beeps as the object gets closer.
- Side IR: triggers medium warning beeps for side hazards.
- Bottom IR: triggers sharp warning beeps for potholes or dropped edges.
- SOS alarm buzzer: loud emergency buzzer activated when the SOS button is held for the configured time.
- SMS: the system sends a text message to the configured emergency phone with a Google Maps link if the GPS fix is valid.

## Testing order

1. Power the board and open the Serial Monitor at 115200.
2. Verify that the startup message Smart Blind Stick Ready. appears.
3. Move a hand in front of the ultrasonic sensor and confirm the obstacle buzzer changes with distance.
4. Test the bottom IR sensor over a gap or edge.
5. Test the side IR sensor near a nearby object.
6. Go outdoors to get GPS lock, then hold the SOS button for 1.5 seconds.
7. Confirm the SOS buzzer triggers and the configured contact receives an SMS with a Google Maps location.

## Notes

The project is designed to be low-cost and practical rather than fully commercial. It is a useful prototype for assistive technology, education, and rapid prototyping around blind-navigation support.

This workspace keeps the original concept while making the code more organized and easier to maintain across multiple files.
