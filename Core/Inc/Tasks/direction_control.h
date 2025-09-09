/*
 * direction_control.h
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#ifndef INC_TASKS_DIRECTION_CONTROL_H_
#define INC_TASKS_DIRECTION_CONTROL_H_

#define SERVO_CENTER_VALUE 3000

#include "stm32l4xx_hal.h"
#include "common_functions.h"

extern TIM_HandleTypeDef htim2;

void direction_control(void* pvParameters);

#endif /* INC_TASKS_DIRECTION_CONTROL_H_ */
