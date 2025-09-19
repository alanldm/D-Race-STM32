/*
 * start_tasks.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Alan LIMA DE MEDEIROS, Gabriel ROBERTO LIMA
 */
#include "start_tasks.h"

void start_tasks(void){
//	xTaskCreate(print_uart,					/* Function that implements the task. */
//				"UART Debug",	     		/* Text name for the task. */
//				configMINIMAL_STACK_SIZE,  	/* Stack size in words, not bytes. */
//				NULL,    					/* Parameter passed into the task. */
//				1,							/* Priority at which the task is created. */
//				NULL);      				/* Used to pass out the created task's handle. */

	/*MESSAGE QUEUES*/
	// spi_communication to decode task
	data_queue = xQueueCreate(1, sizeof(dataFrame_t));
	speed_queue = xQueueCreate(1, sizeof(float));
	direction_queue = xQueueCreate(1, sizeof(float));
	reverse_break_queue = xQueueCreate(1, sizeof(float));
	buzzer_queue = xQueueCreate(1, sizeof(uint32_t));
	honker_queue = xQueueCreate(1, sizeof(uint32_t));
	arm_queue = xQueueCreate(1, sizeof(dataFrame_t));
	//!todo: include queue creation verification

	/*TASKS*/
	//Direction task
	xTaskCreate(direction_control, "Direction Control", configMINIMAL_STACK_SIZE, NULL, 2, NULL);

	//Speed Control Task
	xTaskCreate(speed_control, "Speed Control", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	//SPI Communication
	xTaskCreate(spi_com, "SPI Communication", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	//Decoding and Spread data
	xTaskCreate(decode, "Decode received data", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	// Buzzer
	xTaskCreate(buzzer, "Buzzing and singing", 5*configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	// Honker
	xTaskCreate(honker, "Honking and buzzing", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	// I2C Communication
	BaseType_t err = xTaskCreate(telemetry, "Telemetry data", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	// Robotic Arm
	err = xTaskCreate(robotic_arm, "Robotic arm", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
}

/*
* FreeRTOS callback function for stack overflow detection
*/
void vApplicationStackOverflowHook( TaskHandle_t xTask, signed char *pcTaskName )
{
	const char msg[] = "Stack Overflow!\r\n";
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

    while(1);
    NVIC_SystemReset();
}

/*
* FreeRTOS callback function for heap overflow detection
*/
void vApplicationMallocFailedHook( void )
{
	const char msg[] = "Heap Overflow!\r\n";
	HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

    while(1);
    NVIC_SystemReset();
}
