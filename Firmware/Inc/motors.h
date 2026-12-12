/*
 * motors.h
 *
 *  Created on: Aug 18, 2026
 *      Author: henryto
 */

#ifndef INC_MOTORS_H_
#define INC_MOTORS_H_

#define GRABBER_SPEED_STOP 0
#define GRABBER_SPEED_CENTER 128
#define MAX_TIMER_COUNTS 4095

#include <stdint.h>

void motors_init();
float calculate_duty_cycle(uint8_t pwm);
void set_motor_pwm(uint8_t pwm);
void reset_motors();

#endif /* INC_MOTORS_H_ */
