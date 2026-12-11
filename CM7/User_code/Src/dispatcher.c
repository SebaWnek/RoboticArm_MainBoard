#include "dispatcher.h"
#include "main.h"
#include "tx_api.h"
#include "test.h"
#include "udp.h"
#include "motors.h"
#include "pid.h"
#include "string_send.h"
#include "kinematics.h"

static void invoke(message_data_t *message);

/**
 * @brief  Dispatcher thread entry. Dispatches messages received from the UDP socket to the appropriate handler.
 * @param empty: Unused
 * @retval none
 */
VOID dispatcher_thread_entry(ULONG empty)
{
	message_data_t message_data;
	while (1)
	{
		memset(&message_data, 0, sizeof(message_data));
		tx_queue_receive(&dispatcher_queue, &message_data, TX_WAIT_FOREVER);
		invoke(&message_data);
	}
}

/**
 * @brief  Emergency invoke. Invokes the appropriate handler for an emergency message without waiting in the queue.
 * The emergency flag is in the second header byte; the message itself is unchanged.
 * Should be used only for simple and important messages that need to be invoked ASAP, such as emergency stop or reset commands.
 * @param message: Pointer to the emergency message data.
 * @retval none
 */
void emergency_invoke(message_data_t *message)
{
	invoke(message);
}

/**
 * @brief  Invoke. Invokes the appropriate handler for a message based on its function code.
 * @param message: Pointer to the message data.
 * @retval none
 */
static void invoke(message_data_t *message)
{
	switch (message->function_code)
	{
		case LED_TOGGLE:
			led_toggle(message);
			break;
		case MOTOR_SET_SPEED:
			motors_set_speed(message);
			break;
		case MOTOR_STOP:
			kinematics_stop();
			motors_stop(message);
			break;
		case MOTOR_DISABLE:
			motors_disable(message);
			break;
		case MOTOR_INIT:
			motors_init(message);
			break;
		case PID_ENABLE:
			pid_enable();
			break;
		case PID_DISABLE:
			pid_disable();
			break;
		case PID_SET_SETPOINT:
			pid_set_setpoint(message);
			break;
		case PID_SET_SETPOINT_ALL:
			pid_set_setpoint_all(message);
			break;
		case KINEMATICS_SET_TARGET_POSITION:
			kinematics_set_target_position(message);
			break;
		case MOTORS_SET_MAX_SPEED:
			motors_set_max_speed(message);
			break;
		case KINEMATICS_STOP:
			kinematics_stop();
			break;
		case KINEMATICS_START:
			pid_enable(); // Won't work if PID is disabled, so enable it first
			kinematics_start();
			break;
		default:
			DEBUG_PRINTF("Unknown function code: %d\n", message->function_code);
			send_error_message("Unknown function code\n", sizeof("Unknown function code\n") - 1U);
			uint8_t return_message[2] = {(uint8_t)UNKNOWN_FUNCTION, message->function_code};
			Udp_Send(return_message, sizeof(return_message));
			break;
	}
}
