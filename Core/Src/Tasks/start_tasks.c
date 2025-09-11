/*
 * start_tasks.c
 *
 *  Created on: Sep 9, 2025
 *      Author: alan
 */
#include "start_tasks.h"

void start_tasks(void){
//	xTaskCreate(print_uart,					/* Function that implements the task. */
//				"UART Debug",	     		/* Text name for the task. */
//				configMINIMAL_STACK_SIZE,  	/* Stack size in words, not bytes. */
//				NULL,    					/* Parameter passed into the task. */
//				1,							/* Priority at which the task is created. */
//				NULL);      				/* Used to pass out the created task's handle. */

	//Direction task
	xTaskCreate(direction_control, "Direction Control", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	//Speed Control Task
	xTaskCreate(speed_control, "Speed Control", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	//SPI Communication
	xTaskCreate(spi_com, "SPI Communication", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
}
