/*
 * telemetry.c
 *
 *  Created on: 8 gru 2026
 *      Author: sebaw
 */

#include "telemetry.h"
#include "shared_memory.h"
#include "ipc.h"
#include "pid.h"
#include "stm32h7xx_hal.h"

// @TODO: Expand when more data available
uint32_t telemetry_data[5] = {0}; // Telemetry data for each axis

static void gather_data(void);

void telemetry_send()
{
	gather_data(); // Gather telemetry data from the system

	for (uint8_t i = 0; i < 5; i++)
	{
		ipc_data.cm4_to_cm7.data[i] = telemetry_data[i]; // Copy telemetry data to shared memory
	}
	ipc_data.cm4_to_cm7.command = CMD_TELEMETRY;
	__DMB(); // Ensure memory operations are completed before signaling
	signal_ipc_event(); // Signal CM7 that telemetry data is ready
}

static void gather_data(void)
{
	for (uint8_t i = 0; i < 5; i++)
		{
			telemetry_data[i] = get_corrected_position(i); // Get the current position of each axis
		}
	// @TODO: Expand when more data available
}
