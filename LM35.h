#ifndef LM35_H_
#define LM35_H_

#include <avr/io.h>

void LM35_init();
float LM35_readTemperature();

#endif /* LM35_H_ */