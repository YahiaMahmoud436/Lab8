#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/pgmspace.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "UART.h"
#include "LM35.h"
#include "motor.h"
#include "Button.h"

void UART_sendString_P(const char *str)
{
	char c;
	while ((c = pgm_read_byte(str++)))
	{
		UART_sendChar(c);
	}
}

typedef enum {
	MOTOR_STATE_STOP,
	MOTOR_STATE_FORWARD
} MotorState_t;

QueueHandle_t xMotorStateQueue;
SemaphoreHandle_t xUART_Mutex;

/* ---------------- TASK : BUTTON MONITOR ---------------- */
void vTask_ButtonMonitor(void *pv)
{
	uint8_t button_override_active = 0;
	MotorState_t stop_state = MOTOR_STATE_STOP;

	for (;;)
	{
		// ?? ??????? ?????? Button.h
		if (BUTTON_isPressed())
		{
			if (!button_override_active)
			{
				button_override_active = 1;
				xQueueSend(xMotorStateQueue, &stop_state, portMAX_DELAY);
				
				if (xSemaphoreTake(xUART_Mutex, portMAX_DELAY) == pdTRUE)
				{
					UART_sendString_P(PSTR("[Button] Pressed: OVERRIDE - Motor Forced OFF\r\n"));
					xSemaphoreGive(xUART_Mutex);
				}
			}
		}
		else
		{
			if (button_override_active)
			{
				button_override_active = 0;
				if (xSemaphoreTake(xUART_Mutex, portMAX_DELAY) == pdTRUE)
				{
					UART_sendString_P(PSTR("[Button] Released: Resuming Temperature Control\r\n"));
					xSemaphoreGive(xUART_Mutex);
				}
			}
		}
		vTaskDelay(pdMS_TO_TICKS(50));
	}
}

/* ---------------- TASK : TEMPERATURE MONITOR ---------------- */
void vTask_TemperatureMonitor(void *pv)
{
	uint8_t current_temp;
	MotorState_t next_state;
	uint8_t temp_val, h, t, o;

	for (;;)
	{
	
		current_temp = (uint8_t)LM35_readTemperature();
		
		if (current_temp > 25)
		next_state = MOTOR_STATE_FORWARD;
		else
		next_state = MOTOR_STATE_STOP;

		if (xSemaphoreTake(xUART_Mutex, portMAX_DELAY) == pdTRUE)
		{
			UART_sendString_P(PSTR("[Temp] Reading: "));
			
			temp_val = current_temp;
			h = 0; t = 0;
			while (temp_val >= 100) { h++; temp_val -= 100; }
			while (temp_val >= 10)  { t++; temp_val -= 10; }
			o = temp_val;
			
			if (h > 0) UART_sendChar(h + '0');
			if (h > 0 || t > 0) UART_sendChar(t + '0');
			UART_sendChar(o + '0');
			
			UART_sendString_P(PSTR(" C -> Desired State: "));
			
			if(next_state == MOTOR_STATE_FORWARD)
			UART_sendString_P(PSTR("FORWARD\r\n"));
			else
			UART_sendString_P(PSTR("STOP\r\n"));
			
			xSemaphoreGive(xUART_Mutex);
		}

		xQueueSend(xMotorStateQueue, &next_state, portMAX_DELAY);
		vTaskDelay(pdMS_TO_TICKS(1000));
	}
}

/* ---------------- TASK : MOTOR CONTROL ---------------- */
void vTask_MotorControl(void *pv)
{
	MotorState_t received_state;

	for (;;)
	{
		if (xQueueReceive(xMotorStateQueue, &received_state, portMAX_DELAY) == pdTRUE)
		{
			if (BUTTON_isPressed())
			{
				MOTOR_stop();
				if (xSemaphoreTake(xUART_Mutex, portMAX_DELAY) == pdTRUE)
				{
					UART_sendString_P(PSTR("[Motor] Override Active: Staying STOPPED\r\n"));
					xSemaphoreGive(xUART_Mutex);
				}
			}
			else
			{
				if (received_state == MOTOR_STATE_FORWARD)
				MOTOR_start();
				else
				MOTOR_stop();

				if (xSemaphoreTake(xUART_Mutex, portMAX_DELAY) == pdTRUE)
				{
					UART_sendString_P(PSTR("[Motor] Executing: "));
					if(received_state == MOTOR_STATE_FORWARD)
					UART_sendString_P(PSTR("FORWARD\r\n"));
					else
					UART_sendString_P(PSTR("STOP\r\n"));
					
					xSemaphoreGive(xUART_Mutex);
				}
			}
		}
	}
}

/* ---------------- MAIN ---------------- */
int main(void)
{
	UART_init(9600);
	LM35_init();
	MOTOR_init();
	BUTTON_init();

	xMotorStateQueue = xQueueCreate(2, sizeof(MotorState_t));
	xUART_Mutex = xSemaphoreCreateMutex();

	if (xMotorStateQueue != NULL && xUART_Mutex != NULL)
	{
		xTaskCreate(vTask_ButtonMonitor, "BTN", 85, NULL, 3, NULL);
		xTaskCreate(vTask_MotorControl, "MTR", 85, NULL, 2, NULL);
		xTaskCreate(vTask_TemperatureMonitor, "TMP", 85, NULL, 1, NULL);
		
		UART_sendString_P(PSTR("System Init OK\r\n"));
		vTaskStartScheduler();
	}
	else
	{
		UART_sendString_P(PSTR("ERROR: Failed to create Queue or Mutex!\r\n"));
	}

	while (1);
}
