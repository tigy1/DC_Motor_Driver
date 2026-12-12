/*
 * temperature.h
 *
 *  Created on: Aug 26, 2026
 *      Author: henryto
 */

#ifndef INC_TEMPERATURE_H_
#define INC_TEMPERATURE_H_

#define TEMP_ADDRESS (0x48 << 1)
#define TEMP_READ_REG 0x00
#define TEMP_TLOW_REG 0x02
#define TEMP_THIGH_REG 0x03

#define TEMP_FAULT 0x01

void temp_init();
void temp_read();
float calculate_temp();

#endif /* INC_TEMPERATURE_H_ */
