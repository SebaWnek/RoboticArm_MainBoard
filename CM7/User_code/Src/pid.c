/*
 * pid.c
 *
 *  Created on: 7 gru 2026
 *      Author: sebaw
 */

#include "pid.h"
#include "ipc.h"
#include "shared_memory.h"
#include "stm32h7xx_hal.h"


void pid_enable()
{
	ipc_data.cm7_to_cm4.command = CMD_ENABLE_PID;
	__DMB();
	signal_ipc_event();
}
void pid_disable()
{
	ipc_data.cm7_to_cm4.command = CMD_DISABLE_PID;
	__DMB();
	signal_ipc_event();
}

void pid_set_setpoint(message_data_t *message)
{
	ipc_data.cm7_to_cm4.command = CMD_SET_PID_SETPOINT;
	ipc_data.cm7_to_cm4.data[0] = message->data.pid_set_setpoint_data.axis;
	ipc_data.cm7_to_cm4.data[1] = message->data.pid_set_setpoint_data.setpoint;
	__DMB();
	signal_ipc_event();
}

void pid_set_setpoint_all(message_data_t *message)
{
	ipc_data.cm7_to_cm4.command = CMD_SET_PID_SETPOINT_ALL;
	for (int i = 0; i < 5; i++)
	{
		ipc_data.cm7_to_cm4.data[i] = message->data.pid_set_setpoint_all_data.setpoints[i];
	}
	__DMB();
	signal_ipc_event();
}


void pid_set_setpoint_all_from_kinematics(uint16_t setpoints[5])
{
	ipc_data.cm7_to_cm4.command = CMD_SET_PID_SETPOINT_ALL;
	for (int i = 0; i < 5; i++)
	{
		ipc_data.cm7_to_cm4.data[i] = setpoints[i];
	}
	__DMB();
	signal_ipc_event();
}
