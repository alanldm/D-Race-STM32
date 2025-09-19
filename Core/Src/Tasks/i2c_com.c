/*
 * i2c_com.c
 *
 *  Created on: Sep 18, 2025
 *      Author: Gabriel ROBERTO LIMA
 */

#include "i2c_com.h"

#define ADXL345_ADDR       	 	(0x53 << 1)
#define ADXL345_REG_DEVID   	0x00
#define ADXL345_REG_POWER_CTL   0x2D
#define ADXL345_REG_DATAX0      0x32
#define ADXL345_REG_DATA_FORMAT 0x31
#define ADXL345_REG_BW_RATE    	0x2C
#define ESP32_ADDR			    (0X54 << 1) // Shift operation is necessary because address is 7 bits

/*FONCTIONS TO CONFIGURE, WRITE AND READ FROM ACCELEROMETER*/

static HAL_StatusTypeDef ADXL345_WriteRegister(uint8_t reg, uint8_t value) {
    uint8_t data[2] = {reg, value};
    return HAL_I2C_Master_Transmit(&hi2c1, ADXL345_ADDR, data, 2, HAL_MAX_DELAY);
}

static HAL_StatusTypeDef ADXL345_ReadRegister(uint8_t reg, uint8_t *value) {
    return HAL_I2C_Mem_Read(&hi2c1, ADXL345_ADDR, reg, 1, value, 1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef ADXL345_Init(void) {
    uint8_t devId;
    if (ADXL345_ReadRegister(ADXL345_REG_DEVID, &devId) != HAL_OK || devId != 0xE5) {
        return HAL_ERROR;
    }
    ADXL345_WriteRegister(ADXL345_REG_DATA_FORMAT, 0x08); // ±2g, full resolution
    ADXL345_WriteRegister(ADXL345_REG_BW_RATE, 0x0A);
    ADXL345_WriteRegister(ADXL345_REG_POWER_CTL, 0x08);
    return HAL_OK;
}

HAL_StatusTypeDef ADXL345_ReadAcceleration(uint16_t *x, uint16_t *y, uint16_t *z) {
    uint8_t data[6];
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, ADXL345_ADDR, ADXL345_REG_DATAX0, 1, data, 6, HAL_MAX_DELAY);
    if (status == HAL_OK) {
        *x = (int16_t)(data[1] << 8 | data[0]);
        *y = (int16_t)(data[3] << 8 | data[2]);
        *z = (int16_t)(data[5] << 8 | data[4]);
    }
    return status;
}

void I2C_MasterTransmit_DMA(uint8_t *data, uint16_t size) {
    HAL_I2C_Master_Transmit_DMA(&hi2c1, (0x54 << 1), data, size);
}

void telemetry(void* pvParameters){
	telemetryFrame_t telemetry;

	ADXL345_Init();

	while(1){
		if(ADXL345_ReadAcceleration(&telemetry.accel_x, &telemetry.accel_y, &telemetry.accel_z) == HAL_OK){
			HAL_I2C_Master_Transmit_DMA(&hi2c1, ESP32_ADDR, (uint8_t*)&telemetry, sizeof(telemetry));
		}
		vTaskDelay(10);
	}
}
