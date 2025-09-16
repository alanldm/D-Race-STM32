/*
 * buzzer.h
 *
 *  Created on: Sep 15, 2025
 *      Author: Italo
 */

#ifndef INC_TASKS_BUZZER_H_
#define INC_TASKS_BUZZER_H_

//#include "stm32l4xx_hal.h"
#include "utils.h"
#include "main.h"

extern TIM_HandleTypeDef htim3;
extern UART_HandleTypeDef huart2;

enum buzzer_notes_t {
    C3 = 642151,
	CS3 = 606103,
	D3 = 572089,
	DS3 = 539983,
    E3 = 509676,
	F3 = 481071,
	FS3 = 454053,
	G3 = 428570,
    GS3 = 404525,
	A3 = 381817,
	AS3 = 360390,
	B3 = 340162,
    C4 = 321063,
	CS4 = 303051,
	D4 = 286044,
	DS4 = 269982,
    E4 = 254830,
	F4 = 240528,
	FS4 = 227032,
	G4 = 214284,
    GS4 = 202262,
	A4 = 190908,
	AS4 = 180194,
	B4 = 170080,
    C5 = 160534,
	CS5 = 151522,
	D5 = 143019,
	DS5 = 134992,
    E5 = 127414,
	F5 = 120263,
	FS5 = 113514,
	G5 = 107143,
    GS5 = 101129,
	A5 = 95453,
	AS5 = 90095,
	B5 = 85039,
    C6 = 80266,
	CS6 = 75761,
	D6 = 71509,
	DS6 = 67495,
    E6 = 63707,
	F6 = 60131,
	FS6 = 56756,
	G6 = 53571,
    GS6 = 50564,
	A6 = 47726,
	AS6 = 45047,
	B6 = 42519,
	REST = 0
};

void buzzer(void* pvParameters);


#endif /* INC_TASKS_BUZZER_H_ */
