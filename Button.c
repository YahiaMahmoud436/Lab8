#include "Button.h"

void BUTTON_init()
{
	// Set button pin as input
	BUTTON_DDR &= ~(1 << BUTTON_BIT);
	// Enable pull-up resistor
	BUTTON_PORT |= (1 << BUTTON_BIT);
}

uint8_t BUTTON_isPressed()
{
	// Check if the button is pressed (active low)
	return !((BUTTON_PIN >> BUTTON_BIT) & 1);
}