/*
 * pid.h
 *
 *  Created on: 7 gru 2026
 *      Author: sebaw
 */

#ifndef INC_PID_H_
#define INC_PID_H_
#include "udp_protocol.h"

void pid_enable();
void pid_disable();
void pid_set_setpoint(message_data_t *message);
void pid_set_setpoint_all(message_data_t *message);
void pid_set_setpoint_all_from_kinematics(uint16_t setpoints[5]);


#endif /* INC_PID_H_ */
