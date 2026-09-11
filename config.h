#ifndef CONFIG_H
#define CONFIG_H

// ================= Sensor Pins =================
#define TRIG_PIN        5
#define ECHO_PIN        18     // use a voltage divider (5V -> 3.3V) before wiring to ESP32

#define IR_BOTTOM_PIN   34     // front-bottom, facing down: pothole / step detection
#define IR_SIDE_PIN     35     // side-top: vehicle / person detection

// ================= Alert Output Pins =================
#define OBSTACLE_BUZZER_PIN  25   // everyday obstacle / pothole / side-hazard beeps
#define SOS_BUZZER_PIN        14   // dedicated LOUD alarm buzzer, only for SOS - alerts anyone nearby
#define VIBRATOR_PIN          26

// ================= Input Pins =================
#define SOS_BUTTON_PIN         27  // active LOW (internal pull-up)

// ================= GPS (UART1, remapped pins) =================
#define GPS_RX_PIN   32   // ESP32 RX <- GPS TX
#define GPS_TX_PIN   33   // ESP32 TX -> GPS RX (optional)
#define GPS_BAUD     9600

// ================= GSM / SIM800L (UART2, default pins) =================
#define GSM_RX_PIN   16   // ESP32 RX2 <- SIM800L TX
#define GSM_TX_PIN   17   // ESP32 TX2 -> SIM800L RX
#define GSM_BAUD     9600

// ================= Thresholds =================
#define OBSTACLE_DISTANCE_CM   100   // start warning within this range
#define OBSTACLE_CLOSE_CM      30    // continuous tone below this range
#define SOS_HOLD_MS             1500  // hold time to confirm SOS press (avoids accidental trigger)
#define SOS_ALARM_DURATION_MS   6000  // how long the on-stick SOS buzzer sounds

// >>> SET THE OWNER / CARETAKER PHONE NUMBER HERE (with country code) <<<
#define SOS_PHONE_NUMBER  "+91XXXXXXXXXX"

#endif
