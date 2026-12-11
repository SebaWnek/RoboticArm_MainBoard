/*
 * motors.h
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#ifndef INC_MOTORS_H_
#define INC_MOTORS_H_

#include "stdint.h"

#define LEFT 0U
#define RIGHT 1U

void motors_init(void);
void motors_set_speed(uint8_t axis, uint8_t direction, uint8_t speed);
void motors_stop();
void motors_disable();
void motors_set_max_speed(uint8_t speed);

#endif /* INC_MOTORS_H_ */
