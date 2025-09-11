/*
 * spi_com.h
 *
 *  Created on: Sep 11, 2025
 *      Author: Gabriel ROBERTO LIM
 */

#ifndef INC_TASKS_SPI_COM_H_
#define INC_TASKS_SPI_COM_H_

#include "stm32l4xx_hal.h"
#include "utils.h"

extern SPI_HandleTypeDef hspi1;

void spi_com(void* pvParameters);
void decode(void* pvParameters);

#endif /* INC_TASKS_SPI_COM_H_ */
