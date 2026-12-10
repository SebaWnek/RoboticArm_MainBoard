#include "string_send.h"
#include "udp_protocol.h"
#include "udp.h"
#include "debug_printf.h"
#include <string.h>

void send_text_message(uint8_t function_code, const char *text, size_t length)
{
	message_data_t message_data = {0};
	char *text_payload;

	switch (function_code)
	{
	case INFO_MESSAGE:
		text_payload = message_data.data.info_message_data.text;
		break;
	case ERROR_MESSAGE:
		text_payload = message_data.data.error_message_data.text;
		break;
	default:
		DEBUG_PRINTF("G7: Invalid text message function code: %u\n", function_code);
		return;
	}

	if ((length > UDP_PROTOCOL_TEXT_SIZE) || ((text == NULL) && (length != 0U)))
	{
		DEBUG_PRINTF("G7: Invalid text message length: %u\n", (unsigned int)length);
		return;
	}

	message_data.function_code = function_code;
	if (length != 0U)
	{
		memcpy(text_payload, text, length);
	}

	UINT status = Udp_Send((const uint8_t *)&message_data, sizeof(message_data));
	if (status != NX_SUCCESS)
	{
		DEBUG_PRINTF("G7: Text message UDP send failed: %u\n", status);
	}
}

void send_info_message(const char *text, size_t length)
{
	send_text_message(INFO_MESSAGE, text, length);
}

void send_error_message(const char *text, size_t length)
{
	send_text_message(ERROR_MESSAGE, text, length);
}
