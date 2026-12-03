#include "shared_memory.h"
#include "debug_printf.h"
#include "string.h"
#include "stm32h7xx.h"

volatile IPC_Data ipc_data
    __attribute__((section(".ipc_shared"), aligned(32)));

_Static_assert(sizeof(IPC_Data) <= 4096,
               "IPC structure too large!");

void shared_memory_prepare(void)
{
	memset((void *)&ipc_data, 0, sizeof(ipc_data));
	__DMB();
	ipc_data.initialized = 0;
	__DMB();
}

void shared_memory_init(void)
{
	memset((void *)&ipc_data, 0, sizeof(ipc_data));

    __DMB();
	ipc_data.initialized = 1;
	__DMB();
}

void shared_memory_wait_for_init(void)
{
	// Happens only once so we can afford spinlock waiting for the other core to initialize the shared memory
	while (ipc_data.initialized == 0)
	{
		HAL_Delay(1); // Wait for 1 ms before checking again
	}
	DEBUG_PRINTF("Shared memory initialized!\n");
}
