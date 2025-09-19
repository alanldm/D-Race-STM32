/*
 * start_tasks.h
 *
 *  Created on: Sep 9, 2025
 *      Author: alan
 */

#ifndef INC_TASKS_START_TASKS_H_
#define INC_TASKS_START_TASKS_H_

#include "FreeRTOS.h"
#include "direction_control.h"
#include "speed_control.h"
#include "uart_debug.h"
#include "spi_com.h"
#include "buzzer.h"
#include "honker.h"
#include "i2c_com.h"
#include "robotic_arm.h"

#include <string.h>


void start_tasks(void);

#endif /* INC_TASKS_START_TASKS_H_ */
