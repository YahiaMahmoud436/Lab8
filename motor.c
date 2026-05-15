#include "motor.h"
#include <avr/io.h>

void MOTOR_init()
{
	// Set motor direction pins as output only
	MOTOR_DDR |= (1 << MOTOR_PIN1) | (1 << MOTOR_PIN2);
	// Initialize motor to stop
	MOTOR_stop();
}

void MOTOR_start()
{
	// Set motor direction (Forward)
	MOTOR_PORT |= (1 << MOTOR_PIN1);
	MOTOR_PORT &= ~(1 << MOTOR_PIN2);
}

void MOTOR_stop()
{
	// Stop motor by setting both direction pins low
	MOTOR_PORT &= ~((1 << MOTOR_PIN1) | (1 << MOTOR_PIN2));
}