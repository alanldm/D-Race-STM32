/*
 * honker.c
 *
 *  Created on: Sep 16, 2025
 *      Author: italo
 */

#include "honker.h"

static void honk(void);

void honker(void* pvParameters) {
	uint32_t buttons;
	TIM3->PSC = 5;

	while(1) {
		xQueueReceive(honker_queue, &buttons, portMAX_DELAY);
		if((buttons & (1 << 3)) != 0) {
			honk();
		}
	}
}

static void honk(void) {
	TIM3->ARR = HONKER_NOTE/5;
	TIM3->CCR2 = TIM3->ARR/2;

	vTaskDelay(100);

	TIM3->ARR = REST/5;
	TIM3->CCR2 = TIM3->ARR/2;

	vTaskDelay(100);

	TIM3->ARR = HONKER_NOTE/5;
	TIM3->CCR2 = TIM3->ARR/2;

	vTaskDelay(100);

	TIM3->ARR = REST/5;
	TIM3->CCR2 = TIM3->ARR/2;
}
