/*
 * common_functions.h
 *
 *  Created on: Sep 9, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#ifndef INC_TASKS_UTILS_H_
#define INC_TASKS_UTILS_H_

#include "FreeRTOS.h"
#include "queue.h"

/*COMMON OBJECTS AND VARIABLES*/
extern QueueHandle_t data_queue;
extern QueueHandle_t speed_queue;
extern QueueHandle_t direction_queue;

/*COMMON STRUCTS*/

// Data frame struct
typedef struct dataFrame {
    uint32_t buttons ;
    float left_joystick_x_axis ;
    float left_joystick_y_axis ;
    float right_joystick_x_axis ;
    float right_joystick_y_axis ;
    float LT ;
    float RT ;
} dataFrame_t ;

/* COMMON FUNCTION PROTOTYPES*/
long map(long x, float in_min, float in_max, long out_min, long out_max);

#endif /* INC_TASKS_UTILS_H_ */
