/*
 * direction_control.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "direction_control.h"

void direction_control(void* pvParameters){

	uint16_t analog_value = 0; //Represents value received from direction stick
	uint16_t increment = 256;
	uint16_t servo_max = 3400;
	uint16_t servo_min = 2600;

	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
	while(1){
		//Converts analog values into values between servo min and max values;
		uint16_t duty_cycle = map(analog_value, 1, 1024, servo_min, servo_max);

		TIM2->CCR2 = duty_cycle;

		//Increments values to sweep from left to right. It was used only for tests
		analog_value += increment;
		if(analog_value >= 1024) analog_value = 0;

		vTaskDelay(1000);
	}
}

/*Mapping function*/
long map(long x, long in_min, long in_max, long out_min, long out_max) {
    //Avoids division by 0
	if (in_max == in_min) return out_min;

    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
