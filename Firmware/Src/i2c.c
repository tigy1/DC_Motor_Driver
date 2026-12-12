/*
 * i2c.c
 *
 *  Created on: Aug 18, 2026
 *      Author: henryto
 */

#include "i2c.h"
#include "main.h"
#include "motors.h"

//computer communication globals
uint8_t i2c_slave_rx[SLAVE_RX]; //3 bytes
uint8_t i2c_slave_tx[SLAVE_TX]; //7 bytes

//////////////////////////////////////////////////
// Debugger variables
volatile HAL_I2C_StateTypeDef i2c1_state;
volatile HAL_I2C_ModeTypeDef i2c1_mode;
volatile HAL_LockTypeDef i2c1_lock;
volatile uint32_t i2c1_error;
volatile uint32_t i2c1_isr;
volatile uint16_t i2c1_bytes_remaining;
volatile uint8_t i2c1_bus_busy;

void i2c1_read_state(void)
{
    i2c1_state = HAL_I2C_GetState(&hi2c1);
    i2c1_mode = HAL_I2C_GetMode(&hi2c1);
    i2c1_lock = hi2c1.Lock;
    i2c1_error = HAL_I2C_GetError(&hi2c1);

    i2c1_isr = hi2c1.Instance->ISR;
    i2c1_bytes_remaining = hi2c1.XferCount;
    i2c1_bus_busy = (i2c1_isr & I2C_ISR_BUSY) != 0U;
}
//////////////////////////////////////////////////


void slave_read_write(){
	HAL_I2C_EnableListen_IT(&hi2c1);
}

//for slave communication
void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode){
	if (TransferDirection == I2C_DIRECTION_TRANSMIT){
		HAL_I2C_Slave_Seq_Receive_IT(hi2c, i2c_slave_rx, SLAVE_RX, I2C_FIRST_AND_LAST_FRAME);
	}
	else if (TransferDirection == I2C_DIRECTION_RECEIVE){
		uint8_t hardcode = 0x00;
		if(data.speed == 0xD7){
			hardcode = 0xA2;
		} else if(data.speed == 0x29){
			hardcode = 0xF4;
		} else{
			hardcode = 0x4B;
		}

        i2c_slave_tx[0] = 0x5B;
        i2c_slave_tx[1] = 0x70;
        i2c_slave_tx[2] = data.speed;
        i2c_slave_tx[3] = hardcode;
        i2c_slave_tx[4] = 0xFF;
        i2c_slave_tx[5] = 0xFF;
        i2c_slave_tx[6] = 0xFF;

        //        i2c_slave_tx[0] = 0x00;
        //        i2c_slave_tx[1] = data.faults;
        //        i2c_slave_tx[2] = data.speed;
        //        i2c_slave_tx[3] = 0x00;


		HAL_I2C_Slave_Seq_Transmit_IT(hi2c, i2c_slave_tx, SLAVE_TX, I2C_FIRST_AND_LAST_FRAME);
	}
}

void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c){
	if (data.faults != 0){
		return;
	}

    uint8_t received_checksum = i2c_slave_rx[2];
    uint8_t expected_checksum = (uint8_t)(i2c_slave_rx[0] + 0xFF + I2C_CHECKSUM_OFFSET);
    if (received_checksum == expected_checksum) {
        set_motor_pwm(i2c_slave_rx[0]);
    }
}

void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c){
    slave_read_write();
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c){
    if (hi2c->Instance == I2C1) {
        uint32_t err = HAL_I2C_GetError(hi2c);
        if (err & HAL_I2C_ERROR_AF) {
            hi2c->ErrorCode = HAL_I2C_ERROR_NONE; // Clear Master Read NACK error
        }
        HAL_I2C_EnableListen_IT(hi2c); // Re-arm listener
    }
}
