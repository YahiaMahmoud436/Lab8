#ifndef MOTOR_H_
#define MOTOR_H_

#include <avr/io.h>

// Define motor control pins
#define MOTOR_PORT PORTB
#define MOTOR_DDR  DDRB
#define MOTOR_PIN1 PB0
#define MOTOR_PIN2 PB1

void MOTOR_init();
void MOTOR_start();
void MOTOR_stop();

#endif /* MOTOR_H_ */