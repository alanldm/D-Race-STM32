/*
 * direction_control.h
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#ifndef INC_TASKS_DIRECTION_CONTROL_H_
#define INC_TASKS_DIRECTION_CONTROL_H_

#include "stm32l4xx_hal.h"
extern TIM_HandleTypeDef htim2;

void direction_control(void* pvParameters);
long map(long x, long in_min, long in_max, long out_min, long out_max);

#endif /* INC_TASKS_DIRECTION_CONTROL_H_ */
