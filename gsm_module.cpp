#include "gsm_module.h"
#include "globals.h"
#include "config.h"

void initGSM() {
  gsmSerial.begin(GSM_BAUD, SERIAL_8N1, GSM_RX_PIN, GSM_TX_PIN);
  delay(2000);                 // let SIM800L boot / register on network
  gsmSerial.println("AT");
  delay(500);
  gsmSerial.println("AT+CMGF=1"); // text mode SMS
  delay(500);
}

void sendSMS(const char* number, const String &message) {
  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(number);
  gsmSerial.println("\"");
  delay(500);
  gsmSerial.print(message);
  delay(200);
  gsmSerial.write(26);  // Ctrl+Z sends the message
  delay(3000);
}
