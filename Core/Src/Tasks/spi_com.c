/*
 * spi_com.c
 *
 *  Created on: Sep 11, 2025
 *      Author: lima
 */

#include "spi_com.h"

void spi_com(void* pvParameters){

	dataFrame_t send_commands = {10, 1.5, 7.75, 20.83, 78.8, 99, 183.4};
	dataFrame_t received_commands = {0};

	while(1){
			HAL_SPI_TransmitReceive_DMA(&hspi1, (uint8_t*)&send_commands, (uint8_t*)&received_commands, sizeof(send_commands));
	}
}
