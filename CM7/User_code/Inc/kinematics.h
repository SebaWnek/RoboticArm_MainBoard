/*
 * inverse_kinematics.h
 *
 *  Created on: 10 gru 2026
 *      Author: sebaw
 */

#ifndef INC_KINEMATICS_H_
#define INC_KINEMATICS_H_

#include "stdint.h"
#include "udp_protocol.h"
#include "tx_api.h"

extern TX_SEMAPHORE kinematics_semaphore;
extern TX_QUEUE kinematics_queue;
extern TX_EVENT_FLAGS_GROUP kinematics_event_flags;
extern double current_position[3] = {0};
extern double current_orientation[2] = {0};
extern double target_position[3] = {0};
extern double target_orientation[2] = {0};

void kinematics_set_target_position(message_data_t *message);
VOID kinematics_thread_entry(ULONG empty);
void set_target_position(double position[3], double orientation[2]);
void set_current_angles(uint32_t angles[5]);
void get_current_position(double position[3], double orientation[2]);
void get_target_angles(uint16_t angles[5]);
double get_deviation_position(void);
double get_deviation_angle(void);
void kinematics_stop(void);
void kinematics_start(void);
void kinematics_init(void);

#endif /* INC_KINEMATICS_H_ */
