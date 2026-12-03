#ifndef IPC_H
#define IPC_H

#define HSEM_ID_10 (10U) /* HW semaphore 10 for IPC */
#define HSEM_ID_11 (11U) /* HW semaphore 11 for IPC */

typedef enum
{
	CMD_NONE = 0,
	CMD_SET_MOTOR_SPEED = 1,
	CMD_STOP_MOTORS = 2,
	CMD_DISABLE_MOTORS = 3,
	CMD_INIT_MOTORS = 4,
	CMD_WRITE_TO_PC = 5
} ipc_commands;

void signal_ipc_event(void);
void process_ipc_event(void);

#endif /* IPC_H */
