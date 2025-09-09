/*
 * direction_control.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "direction_control.h"
#include "stm32l4xx_hal.h"

void direction_control(void* pvParameters){

	uint32_t analog_value; //Analog value received from direction stick

	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
	while(1){
		TIM2->CCR2 = analog_value;
	}
}
