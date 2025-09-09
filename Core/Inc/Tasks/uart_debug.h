/*
 * uart_debug.h
 *
 *  Created on: Sep 9, 2025
 *      Author: alan
 */

#ifndef INC_TASKS_UART_DEBUG_H_
#define INC_TASKS_UART_DEBUG_H_

#include "stm32l4xx_hal.h"
extern UART_HandleTypeDef huart2;

void print_uart(void);

#endif /* INC_TASKS_UART_DEBUG_H_ */
