/*
 * telemetry.c
 *
 *  Created on: 8 gru 2026
 *      Author: sebaw
 */

#include "telemetry.h"
#include "udp_protocol.h"
#include "shared_memory.h"
#include "udp.h"
#include "debug_printf.h"
#include "stm32h7xx_hal.h"
#include "kinematics.h"

static telemetry_data_t telemetry_data = {0};

static void gather_data(uint32_t *data)
{
	__DMB();
	for (uint8_t i = 0; i < 5; i++)
	{
		telemetry_data.axis_positions[i] = (uint16_t)data[i];
	}
	for (uint8_t i = 0; i < 3; i++)
	{
		telemetry_data.current_position[i] = (float)current_position[i];
		telemetry_data.target_position[i] = (float)target_position[i];
	}
	for (uint8_t i = 0; i < 2; i++)
	{
		telemetry_data.current_orientation[i] = (float)current_orientation[i];
		telemetry_data.target_orientation[i] = (float)target_orientation[i];
	}
	// @TODO: Gather additional telemetry from CM7 peripherals.
}

void telemetry_send(uint32_t *data)
{
	message_data_t message_data = {0};

	gather_data(data);
	message_data.function_code = TELEMETRY;
	message_data.data.telemetry_data = telemetry_data;

	UINT status = Udp_Send((uint8_t *)&message_data, sizeof(message_data));
	if (status != NX_SUCCESS)
	{
		DEBUG_PRINTF("G7: Telemetry UDP send failed: %u\n", status);
	}
}

