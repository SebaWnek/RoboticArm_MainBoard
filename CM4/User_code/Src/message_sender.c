/*
 * message_sender.c
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#include "message_sender.h"
#include "ipc.h"
#include "shared_memory.h"
#include "debug_printf.h"
#include "string.h"
#include "stm32h7xx_hal.h"

void send_data_to_pc(uint8_t *data, uint8_t length)
{
	// Ensure the length does not exceed the shared data size
	if (length > SHARED_DATA_SIZE * sizeof(uint32_t))
	{
		DEBUG_PRINTF("CM4: Error: Data length exceeds shared memory capacity.\n");
		// Handle error: length exceeds shared memory capacity
		return;
	}

	volatile uint8_t *dst = (volatile uint8_t *)ipc_data.cm4_to_cm7.data;

	// Copy the data to the shared memory by byte
	for (size_t i = 0; i < length; ++i)
	    dst[i] = data[i];
	ipc_data.cm4_to_cm7.command = CMD_WRITE_TO_PC;
	// Pad the remaining bytes with zeros if length is less than SHARED_DATA_SIZE * sizeof(uint32_t)
	if(length < SHARED_DATA_SIZE * sizeof(uint32_t))
	{
		for (size_t i = length; i < SHARED_DATA_SIZE * sizeof(uint32_t); ++i)
		    dst[i] = 0;
	}
	// Ensure memory operations are completed before signaling
	__DMB();

	// Signal the CM7 core that an IPC event has occurred
	signal_ipc_event();
}
