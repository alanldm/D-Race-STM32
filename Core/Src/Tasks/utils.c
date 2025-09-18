/*
 * common_functions.c
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "utils.h"

QueueHandle_t data_queue;
QueueHandle_t speed_queue;
QueueHandle_t direction_queue;
QueueHandle_t reverse_break_queue;
QueueHandle_t buzzer_queue;
QueueHandle_t honker_queue;
QueueHandle_t QueueHandle_t;


/*Mapping function*/
long map(float x, float in_min, float in_max, long out_min, long out_max) {
    //Avoids division by 0
	if (in_max == in_min) return out_min;

    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
