/*
 * adc.c
 *
 *  Created on: Aug 22, 2026
 *      Author: henryto
 */

#include "adc.h"
#include "motors.h"
#include "main.h"

volatile uint8_t voltage_flag = 0;
volatile uint8_t current_flag = 0;

uint16_t curr_buff[NUM_SAMPLES];

void voltage_read(){
	if(!voltage_flag){
	    voltage_flag = 1;
	    if (HAL_ADC_Start_IT(&hadc2) != HAL_OK) {
	        voltage_flag = 0;
	    }
	}
}

void current_read(){
	if(!current_flag){
		current_flag = 1;
		if (HAL_ADC_Start_DMA(&hadc1, (uint32_t*)curr_buff, NUM_SAMPLES) != HAL_OK){
			current_flag = 0;
		}
	}
}

//these are derived equations for voltage & current adc readings, explained in documentation
float convert_adc(uint8_t adc_type, uint32_t adc_val){
	if(adc_type){ //1 for current, 0 for voltage
		float curr_motors = (adc_val*3.3f)/(4096*SHUNT_RESISTANCE*INA240_GAIN);
		return curr_motors;
	} else{
		float v_bat = ((adc_val * 36.2758f) / ADC_MAX_COUNT) + 0.4667f;
		return v_bat;
	}
}

void update_voltage_faults(float voltage){
	if(voltage > VOLTAGE_HIGH_TRIP){
		data.faults |= OVERVOLTAGE_FAULT;
		reset_motors();
	} else if (voltage < VOLTAGE_HIGH_RELEASE){
		data.faults &= ~OVERVOLTAGE_FAULT;
	}

    if (voltage <= VOLTAGE_LOW_TRIP){
        data.faults |= UNDERVOLTAGE_FAULT;
        reset_motors();
    }
    else if (voltage >= VOLTAGE_LOW_RELEASE){
        data.faults &= ~UNDERVOLTAGE_FAULT;
    }
}

void update_current_faults(float current){
	if(current > OVERCURRENT_TRIP){
		data.faults |= OVERCURRENT_FAULT;
		data.last_recorded_current = current;
		reset_motors();
	} else if (current < OVERCURRENT_RELEASE){
		data.faults &= ~OVERCURRENT_FAULT;
	}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc){
	if (hadc == &hadc2){
		data.voltage = convert_adc(VOLTAGE_TYPE, HAL_ADC_GetValue(hadc));
		update_voltage_faults(data.voltage);
		voltage_flag = 0;
	} else if (hadc == &hadc1){
	    HAL_ADC_Stop_DMA(hadc);
		uint32_t sum = 0;
		for(int i = 0; i < NUM_SAMPLES; ++i){
			sum += curr_buff[i];
		}
		uint32_t average_adc = sum/NUM_SAMPLES;
		data.current = convert_adc(CURRENT_TYPE, average_adc);
		update_current_faults(data.current);
	    current_flag = 0;
	}
}
