/*
 * motors.c
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#include "motors.h"
#include "stm32h7xx_hal.h"
#include "shared_memory.h"

void motors_init(message_data_t *message)
{
	ipc_data.cm7_to_cm4.command = CMD_INIT_MOTORS;
	__DMB();
	signal_ipc_event();
}
void motors_set_speed(message_data_t *message)
{
	ipc_data.cm7_to_cm4.data[0] = message->data.motor_set_speed_data.axis;
	ipc_data.cm7_to_cm4.data[1] = message->data.motor_set_speed_data.direction;
	ipc_data.cm7_to_cm4.data[2] = message->data.motor_set_speed_data.speed;
	ipc_data.cm7_to_cm4.command = CMD_SET_MOTOR_SPEED;
	__DMB();
	signal_ipc_event();
}
void motors_stop(message_data_t *message)
{
	ipc_data.cm7_to_cm4.command = CMD_STOP_MOTORS;
	__DMB();
	signal_ipc_event();

}
void motors_disable(message_data_t *message)
{
	ipc_data.cm7_to_cm4.command = CMD_DISABLE_MOTORS;
	__DMB();
	signal_ipc_event();
}


void motors_set_max_speed(message_data_t *message)
{
	ipc_data.cm7_to_cm4.data[0] = message->data.motors_set_max_speed_data.speed;
	ipc_data.cm7_to_cm4.command = CMD_MOTORS_SET_MAX_SPEED;
	__DMB();
	signal_ipc_event();
}
