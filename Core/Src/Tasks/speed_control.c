/*
 * speed_control.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "speed_control.h"

void speed_control(void* pvParameters){

	float speed = 0;
	float brake_reverse;
	float last_speed = 0;
	uint16_t duty_cycle = 0;
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);

	//Defines central value to wait ESC self configuration
	TIM1->CCR3 = 3000;
	vTaskDelay(5000);

	while(1){
		//Gets values from message queue
		xQueueReceive(speed_queue, &speed, portMAX_DELAY);
		xQueueReceive(reverse_break_queue, &brake_reverse, portMAX_DELAY);

		// Maps values between 0 and 1
		speed = (speed + 1) / 12;
		brake_reverse = (brake_reverse + 1) / 8;

		// Pioritize reverse/break
		if (brake_reverse > 0.01f) {
			duty_cycle = 3000 - (brake_reverse * 1000);
			last_speed = -brake_reverse;
		} else {
			duty_cycle = 3000 + (speed * 1000);
			last_speed = speed;
		}

		if(brake_reverse == speed){
			TIM1->CCR3 = 3000;
		}else if(fabs(duty_cycle - TIM1->CCR3) > MAX_SPEED_STEP) {
			if (duty_cycle > TIM1->CCR3) {
				TIM1->CCR3 += MAX_SPEED_STEP;
			} else {
				TIM1->CCR3 -= MAX_SPEED_STEP;
			}
		}else{
			TIM1->CCR3 = duty_cycle;
		}

		vTaskDelay(16);
	}
}
