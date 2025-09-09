/*
 * uart_debug.c
 *
 *  Created on: Sep 9, 2025
 *      Author: alan
 */

#include "uart_debug.h"

void print_uart(void){
	const char msg[] = "Testing...\r\n";

	while(1){
		HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
	}
}
