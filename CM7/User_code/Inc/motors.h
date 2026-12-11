/*
 * motors.h
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#ifndef INC_MOTORS_H_
#define INC_MOTORS_H_

#include "udp_protocol.h"
#include "ipc.h"

void motors_init(message_data_t *message);
void motors_set_speed(message_data_t *message);
void motors_stop(message_data_t *message);
void motors_disable(message_data_t *message);
void motors_set_max_speed(message_data_t *message);

#endif /* INC_MOTORS_H_ */
