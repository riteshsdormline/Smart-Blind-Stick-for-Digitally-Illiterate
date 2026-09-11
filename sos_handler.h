#ifndef SOS_HANDLER_H
#define SOS_HANDLER_H

void initSOS();

// Call every loop(). Handles press-and-hold detection and fires the SOS
// sequence (on-stick alarm buzzer + SMS with GPS location) when confirmed.
void handleSOSButton();

#endif
