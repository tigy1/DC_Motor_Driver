/*
 * adc.h
 *
 *  Created on: Aug 22, 2026
 *      Author: henryto
 */

#ifndef INC_ADC_H_
#define INC_ADC_H_

#define NUM_SAMPLES 128

#define OVERVOLTAGE_FAULT 0x80
#define UNDERVOLTAGE_FAULT 0x40
#define VOLTAGE_LOW_TRIP 11.5f
#define VOLTAGE_LOW_RELEASE 12.5f
#define VOLTAGE_HIGH_TRIP 35.5f
#define VOLTAGE_HIGH_RELEASE 34.5f

#define OVERCURRENT_FAULT 0x04
#define OVERCURRENT_TRIP 1.7f
#define OVERCURRENT_RELEASE 0.8f

#define VOLTAGE_TYPE 0
#define CURRENT_TYPE 1
#define ADC_MAX_COUNT 4095
#define SHUNT_RESISTANCE 0.004f //4mΩ
#define INA240_GAIN 50

void voltage_read();
void current_read();
void update_voltage_faults(float voltage);
void update_current_faults(float current);

#endif /* INC_ADC_H_ */
