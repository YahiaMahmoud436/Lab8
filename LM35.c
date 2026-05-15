#include "LM35.h"
#include <avr/io.h>

void LM35_init()
{
	// Set ADC reference to AVCC
	ADMUX = (1 << REFS0);
	// Enable ADC, set prescaler to 128
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

float LM35_readTemperature()
{
	// Start ADC conversion on channel 0
	ADMUX = (ADMUX & 0xF0) | 0;
	ADCSRA |= (1 << ADSC);

	// Wait for conversion to complete
	while (ADCSRA & (1 << ADSC));

	// Read ADC value
	uint16_t adc_value = ADCW;

	// Convert ADC value to temperature
	float temperature = (float)adc_value * 500.0 / 1024.0;

	return temperature;
}