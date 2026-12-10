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

static void send_text_to_pc(uint32_t command, const char *text, uint8_t length)
{
	const uint32_t capacity = SHARED_DATA_SIZE * sizeof(uint32_t);
	if ((length > capacity) || ((text == NULL) && (length != 0U)))
	{
		DEBUG_PRINTF("CM4: Invalid PC message length or data pointer.\n");
		send_error_message("CM4: Invalid PC message length or data pointer.\n",
				sizeof("CM4: Invalid PC message length or data pointer.\n") - 1U);
		return;
	}

	volatile uint8_t *dst = (volatile uint8_t *)ipc_data.cm4_to_cm7.data;
	for (uint32_t i = 0; i < capacity; ++i)
	{
		dst[i] = (i < length) ? (uint8_t)text[i] : 0U;
	}
	ipc_data.cm4_to_cm7.command = command;
	__DMB();
	signal_ipc_event();
}

void send_info_message(const char *text, uint8_t length)
{
	send_text_to_pc(CMD_WRITE_INFO, text, length);
}

void send_error_message(const char *text, uint8_t length)
{
	send_text_to_pc(CMD_WRITE_ERROR, text, length);
}

