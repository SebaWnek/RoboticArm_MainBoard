#ifndef IPC_H
#define IPC_H

#include "tx_api.h"

#define HSEM_ID_10 (10U) /* HW semaphore 10 for IPC */
#define HSEM_ID_11 (11U) /* HW semaphore 11 for IPC */

typedef enum
{
	CMD_NONE = 0,
	CMD_SET_MOTOR_SPEED = 1,
	CMD_STOP_MOTORS = 2,
	CMD_DISABLE_MOTORS = 3,
	CMD_INIT_MOTORS = 4,
	CMD_WRITE_TO_LOG = 6,
	CMD_ENABLE_PID = 7,
	CMD_DISABLE_PID = 8,
	CMD_SET_PID_SETPOINT = 9,
	CMD_SET_PID_SETPOINT_ALL = 10,
	CMD_TELEMETRY = 11,
	CMD_WRITE_INFO = 12,
	CMD_WRITE_ERROR = 13,
	CMD_MOTORS_SET_MAX_SPEED = 14
} ipc_commands;

extern TX_SEMAPHORE ipc_semaphore;

VOID IPC_Thread(ULONG empty);
void signal_ipc_event(void);

#endif /* IPC_H */
