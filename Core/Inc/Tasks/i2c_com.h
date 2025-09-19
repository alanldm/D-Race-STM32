/*
 * i2c_com.h
 *
 *  Created on: Sep 18, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#ifndef INC_TASKS_I2C_COM_H_
#define INC_TASKS_I2C_COM_H_

#include "utils.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;
HAL_StatusTypeDef ADXL345_Init(void);
HAL_StatusTypeDef ADXL345_ReadAcceleration(uint16_t *x, uint16_t *y, uint16_t *z);
void I2C_MasterTransmit_DMA(uint8_t *data, uint16_t size);

void telemetry(void* pvParameters);

#endif /* INC_TASKS_I2C_COM_H_ */
