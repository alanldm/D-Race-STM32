/*
 * spi_com.c
 *
 *  Created on: Sep 11, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "spi_com.h"

void spi_com(void* pvParameters){

	dataFrame_t send_commands = {10, 1.5, 7.75, 20.83, 78.8, 99, 183.4};
	dataFrame_t received_commands;

	while(1){
			HAL_SPI_TransmitReceive_DMA(&hspi1, (uint8_t*)&send_commands, (uint8_t*)&received_commands, sizeof(send_commands));
			xQueueSend(data_queue, &received_commands, portMAX_DELAY);
	}
}

void decode(void* pvParameters){
	dataFrame_t received_frame;

	while(1){
		xQueueReceive(data_queue, &received_frame, portMAX_DELAY);
		xQueueSend(speed_queue, &received_frame.LT, portMAX_DELAY);
		xQueueSend(reverse_break_queue, &received_frame.RT, portMAX_DELAY);
		xQueueSend(direction_queue, &received_frame.right_joystick_x_axis, portMAX_DELAY);

		xQueueSend(buzzer_queue, &received_frame.buttons, 0);
		xQueueSend(honker_queue, &received_frame.buttons, 0);
		xQueueSend(arm_queue, &received_frame, 0);
	}
}
