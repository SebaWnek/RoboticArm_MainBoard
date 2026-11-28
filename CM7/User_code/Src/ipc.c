#include "ipc.h"
#include "shared_memory.h"
#include "stm32h7xx_hal.h"


TX_SEMAPHORE ipc_semaphore;

VOID IPC_Thread(ULONG empty)
{
	while(1)
	{
		// Wait for the semaphore to be released by the CM4 core
		tx_semaphore_get(&ipc_semaphore, TX_WAIT_FOREVER);

		// Process the received command from CM4
		volatile uint32_t command = ipc_data.cm4_to_cm7.command;
		volatile uint32_t *data = ipc_data.cm4_to_cm7.data;

		// Handle the command and data as needed
		switch (command)
		{
			// @TODO: Implement command handling logic here
			default:
				// Unknown command
				break;
		}
	}
}

void signal_ipc_event(void)
{
	// Signal the CM4 core that an IPC event has occurred
	HAL_HSEM_FastTake(HSEM_ID_11); // Take the semaphore to signal the event
	HAL_HSEM_Release(HSEM_ID_11, 0); // Release the semaphore to notify CM4
}
