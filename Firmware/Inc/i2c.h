/*
 * i2c.h
 *
 *  Created on: Aug 18, 2026
 *      Author: henryto
 */

#ifndef INC_I2C_H_
#define INC_I2C_H_

#define SLAVE_TX 7
#define SLAVE_RX 3
#define I2C_CHECKSUM_OFFSET 0x5A

void slave_read_write();
void i2c1_read_state(void);

#endif /* INC_I2C_H_ */
