#include "fdcan.h"
#include "string.h"
#include "pid.h"
#include "ipc.h"
#include "shared_memory.h"
#include "message_sender.h"
#include <stdio.h>

FDCAN_TxHeaderTypeDef   TxHeader;
FDCAN_RxHeaderTypeDef   RxHeader;
uint8_t               	TxData[64];
uint8_t               	RxData[64];
int indx = 0;

static void transmit_message(void);
static void write_text_message_to_cm7(const uint8_t *buffer, uint32_t command);

void fdcan_init()
{
	if(HAL_FDCAN_Start(&hfdcan1)!= HAL_OK)
	{
		Error_Handler();
	}
	if (HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
	{
		/* Notification Error */
		Error_Handler();
	}
	// Initialize the TxHeader with default values
	TxHeader.Identifier = 0x0; // Default identifier, will be set before each transmission
	TxHeader.IdType = FDCAN_STANDARD_ID;
	TxHeader.TxFrameType = FDCAN_DATA_FRAME;
	TxHeader.DataLength = FDCAN_DLC_BYTES_12; // Default data length, will be set before each transmission
	TxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	TxHeader.BitRateSwitch = FDCAN_BRS_ON;
	TxHeader.FDFormat = FDCAN_FD_CAN;
	TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
	TxHeader.MessageMarker = 0;
}

void transmit_request(uint8_t *request_data, uint8_t request_data_length)
{
	TxHeader.Identifier = REQUEST_MESSAGE_ID;
	TxHeader.DataLength = FDCAN_DLC_BYTES_4; // Assuming up to 4 bytes of additional data
	memset(TxData, 0, sizeof(TxData)); // Clear the TxData buffer
	memcpy(TxData, request_data, request_data_length);
	transmit_message();
}

static void transmit_message(void)
{
	if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader, TxData) != HAL_OK)
	{
		/* Transmission request Error */
		Error_Handler();
	}
}

static void write_text_message_to_cm7(const uint8_t *buffer, uint32_t command)
{
	volatile uint8_t *destination = (volatile uint8_t *)ipc_data.cm4_to_cm7.data;
	const size_t data_size = sizeof(ipc_data.cm4_to_cm7.data);

	for (size_t i = 0; i < data_size; ++i)
	{
		destination[i] = buffer[i];
	}

	ipc_data.cm4_to_cm7.command = command;
	__DMB();
	signal_ipc_event();
}

void process_received_message()
{
	uint8_t buffer[64] = {0};
	memcpy(buffer, RxData, sizeof(RxData)); // Copy the received data to a local buffer for processing

	switch(RxHeader.Identifier)
	{
		case DATA_MESSAGE_ID:
			memcpy(axis_positions, buffer, sizeof(axis_positions)); // Copy the received data to the axis_positions array
			pid_calculate(); // Call the PID calculation function to process the new data
			break;
		case INFO_MESSAGE_ID:
			write_text_message_to_cm7(buffer, CMD_WRITE_INFO);
			break;
		case ERROR_MESSAGE_ID:
			write_text_message_to_cm7(buffer, CMD_WRITE_ERROR);
			break;
		default:
			// Unknown message ID, handle error
			DEBUG_PRINTF("G4: Unknown FDCAN message ID: 0x%03X\n", (unsigned int)RxHeader.Identifier);
			char error_message[40];
			int error_length = snprintf(error_message, sizeof(error_message), "G4: Unknown FDCAN message ID: 0x%03X\n", (unsigned int)RxHeader.Identifier);
			if (error_length > 0) send_error_message(error_message, (uint8_t)error_length);
	}
}
