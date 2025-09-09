/*
 * direction_control.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "direction_control.h"

void direction_control(void* pvParameters){

	uint32_t analog_value = 0; //Analog value received from direction stick
	int32_t increment = 256;

	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
	while(1){
		uint16_t duty_cycle = map(1, 1, 1024, 2600, 3400);
		TIM2->CCR2 = duty_cycle;
		analog_value += increment;
		if(analog_value >= 1023) analog_value = 0;
		vTaskDelay(500);
	}
}

/*Mapping function*/
long map(long x, long in_min, long in_max, long out_min, long out_max) {
    //Avoids division per 0
	if (in_max == in_min) {
        return out_min;
    }

    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
