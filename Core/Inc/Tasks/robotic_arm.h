/*
 * robotic_arm.h
 *
 *  Created on: Sep 18, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#ifndef INC_TASKS_ROBOTIC_ARM_H_
#define INC_TASKS_ROBOTIC_ARM_H_

#include "utils.h"
#include "stm32l4xx_hal.h"
#include <utils.h>

extern TIM_HandleTypeDef htim4;

void robotic_arm(void* pvParameters);



#endif /* INC_TASKS_ROBOTIC_ARM_H_ */
