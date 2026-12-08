/*
 * pid.h
 *
 *  Created on: 7 gru 2026
 *      Author: sebaw
 */

#ifndef INC_PID_H_
#define INC_PID_H_

#include "stdint.h"

extern uint16_t axis_positions[5];
extern uint8_t pid_enabled; // Flag to enable or disable PID control

void pid_init();
void pid_calculate();
void pid_enable();
void pid_disable();
void pid_set_setpoint(uint32_t axis_index, uint32_t setpoint);
void pid_set_setpoint_all(const uint32_t setpoints[5]);
uint16_t get_corrected_position(uint8_t axis_index);

#endif /* INC_PID_H_ */
