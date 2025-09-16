/*
 * direction_control.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "direction_control.h"

void direction_control(void* pvParameters){

	uint16_t servo_max = 3400;
	uint16_t servo_min = 2600;
	float direction = 0;

	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
	while(1){

		xQueueReceive(direction_queue, &direction, portMAX_DELAY);
		//Converts analog values into values between servo min and max values;
		uint16_t duty_cycle = map(direction, TRIGGER_HIGH, TRIGGER_LOW, SERVO_MIN_VALUE, SERVO_MAX_VALUE);

		TIM2->CCR2 = duty_cycle;

	}
}
