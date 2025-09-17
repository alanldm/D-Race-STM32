/*
 * honker.h
 *
 *  Created on: Sep 16, 2025
 *      Author: italo
 */

#ifndef INC_TASKS_HONKER_H_
#define INC_TASKS_HONKER_H_

#define HONKER_NOTE 	642151
#define REST      		0

#include "main.h"
#include "utils.h"

extern TIM_HandleTypeDef htim3;
extern UART_HandleTypeDef huart2;

void honker(void* pvParameters);

#endif /* INC_TASKS_HONKER_H_ */
