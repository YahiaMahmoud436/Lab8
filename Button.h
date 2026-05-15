#ifndef BUTTON_H_
#define BUTTON_H_

#include <avr/io.h>

// Define the button port and pins
#define BUTTON_PORT PORTD
#define BUTTON_DDR  DDRD
#define BUTTON_PIN  PIND
#define BUTTON_BIT  PD2

void BUTTON_init();
uint8_t BUTTON_isPressed();

#endif /* BUTTON_H_ */