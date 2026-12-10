#include "ipc.h"
#include "shared_memory.h"
#include "stm32h7xx_hal.h"
#include "udp.h"
#include "debug_printf.h"
#include "main.h"
#include "telemetry.h"
#include "udp_protocol.h"
#include "string_send.h"
#include <string.h>
#include "kinematics.h"


static void process_ipc_event(uint32_t command, uint32_t *data);

VOID IPC_Thread(ULONG empty)
{
	uint32_t data[SHARED_DATA_SIZE] = {0}; // Array to hold the data received from CM4;
	uint32_t command = CMD_NONE; // Variable to hold the command received from CM4
	while(1)
	{
		// Wait for the semaphore to be released by the CM4 core
		tx_semaphore_get(&ipc_semaphore, TX_WAIT_FOREVER);

		__DMB(); // Ensure memory operations are completed before reading shared memory
		// Process the received command from CM4
		command = ipc_data.cm4_to_cm7.command;
		for (size_t i = 0; i < SHARED_DATA_SIZE; ++i)
		    data[i] = ipc_data.cm4_to_cm7.data[i];
		ipc_data.cm4_to_cm7.command = CMD_NONE; // Reset the command after processing
		//memset(ipc_data.cm4_to_cm7.data, 0, sizeof(ipc_data.cm4_to_cm7.data)); // Clear the data after processing

		process_ipc_event(command, data); // Call the function to handle the command and data

		memset(data, 0, sizeof(data)); // Clear the data array after processing
	}
}

static void process_ipc_event(uint32_t command, uint32_t *data)
{
	// Handle the command and data as needed
	switch (command)
	{
		case CMD_WRITE_TO_LOG:
		// @TODO: Adjust size after log will be prepared
		// Process the write to log command
			DEBUG_PRINTF("G7: Log data: %.*s\n",
					(int)sizeof(data),
					(const char *)data);
			DEBUG_SEND_INFO_MESSAGE((const char *)data, UDP_PROTOCOL_TEXT_SIZE);
			Udp_Send((uint8_t *)data, SHARED_DATA_SIZE * sizeof(uint32_t));
			HAL_UART_Transmit(&huart4, (uint8_t *)data, SHARED_DATA_SIZE * sizeof(uint32_t), HAL_MAX_DELAY);
			DEBUG_PRINTF("G7: Sent log data to C0 and PC: %.*s\n",
					(int)sizeof(data),
					(const char *)data);
			DEBUG_SEND_INFO_MESSAGE("G7: Sent log data to C0 and PC\n", sizeof("G7: Sent log data to C0 and PC\n") - 1U);
			break;
		case CMD_TELEMETRY:
			// Process the telemetry command
			telemetry_send(data); // Send telemetry data to PC
			set_current_angles(data); // Update current angles from telemetry data
			// DEBUG_PRINTF("G7: Sent telemetry data to PC\n");
			break;
		case CMD_WRITE_INFO:
			send_text_message(INFO_MESSAGE, (const char *)data, UDP_PROTOCOL_TEXT_SIZE);
			break;
		case CMD_WRITE_ERROR:
			send_text_message(ERROR_MESSAGE, (const char *)data, UDP_PROTOCOL_TEXT_SIZE);
			break;
	// Add more cases for other commands as needed
		default:
		// Unknown command
		break;
	}
}

void signal_ipc_event(void)
{
	// Signal the CM4 core that an IPC event has occurred
	HAL_HSEM_FastTake(HSEM_ID_11); // Take the semaphore to signal the event
	HAL_HSEM_Release(HSEM_ID_11, 0); // Release the semaphore to notify CM4
}
