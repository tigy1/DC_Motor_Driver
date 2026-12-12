/*
 * temperature.c
 *
 *  Created on: Aug 26, 2026
 *      Author: henryto
 */

#include "temperature.h"
#include "motors.h"
#include "main.h"

//temp globals
uint8_t i2c_temp_rx[2];
volatile uint8_t temp_flag = 0;

void temp_init(){
    // TLOW = 95°C -> 0x5F00
    uint8_t tLow[2] = {0x5F, 0x00};

    // THIGH = 105°C -> 0x6900
	uint8_t tHigh[2] = {0x69, 0x00};

	//config high-low ALERT trigger temps
    HAL_I2C_Mem_Write(&hi2c2, TEMP_ADDRESS, TEMP_TLOW_REG, I2C_MEMADD_SIZE_8BIT, tLow, 2, HAL_MAX_DELAY);
    HAL_I2C_Mem_Write(&hi2c2, TEMP_ADDRESS, TEMP_THIGH_REG, I2C_MEMADD_SIZE_8BIT, tHigh, 2, HAL_MAX_DELAY);
}

void temp_read(){
    uint32_t now = HAL_GetTick();
    // Poll temperature sensor every 250ms instead of every clock cycle
    static uint32_t last_temp_poll = 0;
    if ((now - last_temp_poll >= 250) && (temp_flag == 0)){
        last_temp_poll = now;
        if (HAL_I2C_Mem_Read_IT(&hi2c2, TEMP_ADDRESS, TEMP_READ_REG, I2C_MEMADD_SIZE_8BIT, i2c_temp_rx, 2) == HAL_OK){
            temp_flag = 1;
        }
    }
}

float calculate_temp(){
	int16_t raw = ((int16_t)i2c_temp_rx[0] << 8) | i2c_temp_rx[1];
	float temp_f = ((raw/256.0f) * 9.0f / 5.0f) + 32.0f;
	return temp_f;
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c){
    if (hi2c == &hi2c2)
    {
    	temp_flag = 0; //temp IT is ready again
    	data.temp = calculate_temp();
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if (GPIO_Pin == TEMP_ALERT_Pin){
		if (!HAL_GPIO_ReadPin(TEMP_ALERT_GPIO_Port, TEMP_ALERT_Pin)){
			data.faults |= TEMP_FAULT;
			reset_motors(); //turn off motors when detect temp too hot
		} else{
			data.faults &= ~TEMP_FAULT;
		}
	}
}
