/*
 * robotic_arm.c
 *
 *  Created on: Sep 18, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "robotic_arm.h"

void robotic_arm(void* pvParameters){

	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);

	//Defines central value to wait ESC self configuration
	TIM4->CCR1 = 3000;
	TIM4->CCR2 = 3000;
	vTaskDelay(5000);

	while(1){
	}
}
