/*
 * motors.c
 *
 *  Created on: Aug 18, 2026
 *      Author: henryto
 */

#include "motors.h"
#include "main.h"

//PWM Counter Period: 4095
//TIM4 CH1-2 controls motor

void motors_init(void)
{
    // Disable MIC4606 outputs during setup
	  HAL_GPIO_WritePin(BRIDGE_EN_GPIO_Port, BRIDGE_EN_Pin, 0);

    // Begin with a small PWM signal
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 100);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 100);

    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);

    // Enable the gate driver
    HAL_GPIO_WritePin(BRIDGE_EN_GPIO_Port, BRIDGE_EN_Pin, 1);

    // Datasheet startup time is about 100 us
    HAL_Delay(1);

    // Forces the falling edge that activates the low-side drivers
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 0);
}

float calculate_duty_cycle(uint8_t pwm){ //don't use float
    if (pwm == GRABBER_SPEED_STOP || pwm > 230 || pwm < 25){
        return 0.0f;
    }
    return ((int16_t)pwm - GRABBER_SPEED_CENTER)/128.0f;
}

//pwm input range is from 25-230 or 0
//128 is center
void set_motor_pwm(uint8_t pwm){
	data.speed = pwm;
	float duty_cycle = calculate_duty_cycle(pwm);
	if(duty_cycle >= 0){
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, (uint32_t)(duty_cycle * MAX_TIMER_COUNTS));
	} else{
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 0);
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, (uint32_t)(-duty_cycle * MAX_TIMER_COUNTS));
	}
}

void reset_motors(){
	set_motor_pwm(0);
}
