#include "test.h"
#include "main.h"
#include "string_send.h"

VOID LedTest(ULONG empty)
{
	while(1)
	{
		HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
		tx_thread_sleep(1000);
	}
}

void led_toggle(message_data_t *message)
{
	switch (message->data.led_toggle_data.led_id)
	{
		case led_green:
			if (message->data.led_toggle_data.turn_on)
			{
				HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_SET);
			}
			else
			{
				HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_RESET);
			}
			break;
		case led_red:
			if (message->data.led_toggle_data.turn_on)
			{
				HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET);
			}
			else
			{
				HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);
			}
			break;
		case led_yellow:
			if (message->data.led_toggle_data.turn_on)
			{
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_1, GPIO_PIN_SET);
			}
			else
			{
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_1, GPIO_PIN_RESET);
			}
			break;
		default:
			DEBUG_PRINTF("Unknown LED ID: %d\n", message->data.led_toggle_data.led_id);
			send_error_message("Unknown LED ID\n", sizeof("Unknown LED ID\n") - 1U);
			break;
	}
}
