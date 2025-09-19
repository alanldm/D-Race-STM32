/*
 * robotic_arm.c
 *
 *  Created on: Sep 18, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "robotic_arm.h"

void robotic_arm(void* pvParameters){

	dataFrame_t received_data;
	float right_x;
	float right_y;
	uint32_t buttons;
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);

	//Defines central value to wait ESC self configuration
	TIM4->CCR1 = 5000; // between 5000 and 1000
	TIM4->CCR2 = 5000; // between 3600 and 5050
	vTaskDelay(5000);

	while(1){
		xQueueReceive(arm_queue, &received_data, 0);

		right_x = received_data.right_joystick_x_axis;
		right_y = received_data.right_joystick_y_axis;
		buttons = received_data.buttons;

		if((received_data.buttons & (1 << 14)) != 0){
			TIM4->CCR1 = 5000;
			TIM4->CCR2 = 5050;
		}else{
			if(fabs(right_x) > fabs(right_y)){
				right_y = 0;
			}else {
				right_x = 0;
			}

			if(right_x < -0.1){
				if(TIM4->CCR2 > 3600){
					TIM4->CCR2 += 40*right_x;
				}
			}else if(right_x > 0.1){
				if(TIM4->CCR2 < 5050){
					TIM4->CCR2 += 40*right_x;
				}
			}
			if(right_y < -0.1){
				if(TIM4->CCR1 > 1000){
					TIM4->CCR1 += 40*right_y;
				}
			}else if(right_y > 0.1){
				if(TIM4->CCR1 < 5000){
					TIM4->CCR1 += 40*right_y;
				}
			}
		}

		vTaskDelay(10);
	}
}
