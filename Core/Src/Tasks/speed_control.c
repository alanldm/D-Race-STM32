/*
 * speed_control.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "speed_control.h"

void speed_control(void* pvParameters){

	uint16_t speed_trigger = 0; //Represents value received from acceleration trigger
	uint16_t rear_trigger = 0; //Represents value received from rear trigger
	uint16_t increment = 128;
	uint16_t motor_max = 4000;
	uint16_t motor_min = 3000;
	float speed = 0;

	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);

	//Defines central value to wait ESC self configuration
	TIM1->CCR3 = 3000;
	vTaskDelay(5000);

	while(1){
		//Converts analog values into values between servo min and max values;
		xQueueReceive(speed_queue, &speed, portMAX_DELAY);
		uint16_t duty_cycle = map(speed_trigger, 0, 1023, motor_min, motor_max);

		TIM1->CCR3 = 3150;

		//Increments values to increase motor speed. For tests only
		speed_trigger += increment;
		if(speed_trigger >= 1023) speed_trigger = 0;
		vTaskDelay(10);
	}
}
