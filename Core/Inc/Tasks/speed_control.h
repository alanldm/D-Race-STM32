/*
 * speed_control.h
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#ifndef INC_TASKS_SPEED_CONTROL_H_
#define INC_TASKS_SPEED_CONTROL_H_

#include "stm32l4xx_hal.h"
#include <utils.h>
#include <math.h>

extern TIM_HandleTypeDef htim1;

void speed_control(void* pvParameters);

#endif /* INC_TASKS_SPEED_CONTROL_H_ */
