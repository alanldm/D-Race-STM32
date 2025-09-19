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

#define MAX_SPEED_STEP    20
#define SERVO_MAX_VALUE   3400
#define SERVO_MIN_VALUE   2600
#define TRIGGER_LOW      -1.0
#define TRIGGER_HIGH 	  1.0

/*COMMON OBJECTS AND VARIABLES*/
extern QueueHandle_t data_queue;
extern QueueHandle_t speed_queue;
extern QueueHandle_t direction_queue;
extern QueueHandle_t reverse_break_queue;
extern QueueHandle_t buzzer_queue;
extern QueueHandle_t honker_queue;
extern QueueHandle_t arm_queue;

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

typedef struct telemetryFrame{
    uint16_t accel_x;
    uint16_t accel_y;
    uint16_t accel_z;
}telemetryFrame_t;


/* COMMON FUNCTION PROTOTYPES*/
long map(float x, float in_min, float in_max, long out_min, long out_max);

#endif /* INC_TASKS_UTILS_H_ */
