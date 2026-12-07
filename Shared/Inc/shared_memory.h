/**
 * Shared memory header file
 */

#ifndef SHARED_MEMORY_H
#define SHARED_MEMORY_H
#define SHARED_DATA_SIZE 16

#include <stdint.h>

typedef struct SharedMemory {
    volatile uint32_t initialized;
    struct {
		volatile uint32_t command;
		union
		{
			volatile uint32_t data[SHARED_DATA_SIZE]; // @TODO: Change to final structure
		};
	} cm7_to_cm4;
	struct {
		volatile uint32_t command;
		union
		{
			volatile uint32_t data[SHARED_DATA_SIZE]; // @TODO: Change to final structure
		};
	} cm4_to_cm7;
} IPC_Data;

extern volatile IPC_Data ipc_data;

void shared_memory_prepare(void);
void shared_memory_init(void);
void shared_memory_wait_for_init(void);

#endif /* SHARED_MEMORY_H */
