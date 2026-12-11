#include "ipc.h"
#include "stm32h7xx_hal.h"
#include "shared_memory.h"
#include "motors.h"
#include "string.h"
#include "debug_printf.h"
#include "pid.h"
#include "message_sender.h"
#include <stdio.h>

uint32_t command = CMD_NONE; // Variable to hold the command received from CM7
uint32_t data[SHARED_DATA_SIZE] = {0}; // Array to hold the data received from CM7

void signal_ipc_event(void)
{
	// Signal the CM7 core that an IPC event has occurred
	HAL_HSEM_FastTake(HSEM_ID_10); // Take the semaphore to signal the event
	HAL_HSEM_Release(HSEM_ID_10, 0); // Release the semaphore to notify CM7
}

void process_ipc_event(void)
{
	__DMB(); // Ensure memory operations are completed before reading shared memory
	command = ipc_data.cm7_to_cm4.command; // Read the command from shared memory
	for (size_t i = 0; i < SHARED_DATA_SIZE; ++i)
	    data[i] = ipc_data.cm7_to_cm4.data[i];
	ipc_data.cm7_to_cm4.command = CMD_NONE; // Reset the command after processing
	//memset(ipc_data.cm7_to_cm4.data, 0, sizeof(ipc_data.cm7_to_cm4.data)); // Clear the data after processing

	switch (command)
	{
		case CMD_SET_MOTOR_SPEED:
			// Process the set motor speed command
			// Extract the data from the shared memory and set the motor speed accordingly
			motors_set_speed((uint8_t)data[0], // axis
							(uint8_t)data[1], // direction
							(uint8_t)data[2]); // speed
			break;
		case CMD_STOP_MOTORS:
			// Process the stop motors command
			pid_disable(); // Disable PID control before stopping motors
			motors_stop();
			break;
		case CMD_DISABLE_MOTORS:
			// Process the disable motors command
			pid_disable(); // Disable PID control before disabling motors
			motors_disable();
			break;
		case CMD_INIT_MOTORS:
			// Process the init motors command
			motors_init();
			break;
		case CMD_ENABLE_PID:
			pid_enable();
			break;
		case CMD_DISABLE_PID:
			pid_disable();
			break;
		case CMD_SET_PID_SETPOINT:
			pid_set_setpoint(data[0], data[1]);
			break;
		case CMD_SET_PID_SETPOINT_ALL:
			{
				uint32_t setpoints[5];
				for(uint8_t i = 0; i < 5; i++)
				{
					setpoints[i] = data[i];
				}
				pid_set_setpoint_all(setpoints);
			}
			break;
		default:
			// Unknown command, handle error
			DEBUG_PRINTF("G4: Unknown IPC command: %d\n", (int)command);
			char error_message[32];
			int error_length = snprintf(error_message, sizeof(error_message), "G4: Unknown IPC command: %d\n", (int)command);
			if (error_length > 0) send_error_message(error_message, (uint8_t)error_length);
			break;
	}
	memset(data, 0, sizeof(data)); // Clear the data array after processing
}
