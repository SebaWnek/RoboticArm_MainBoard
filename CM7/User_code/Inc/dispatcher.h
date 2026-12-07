#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "stdbool.h"
#include "tx_api.h"
#include "stdint.h"

#define DISPATCHER_MESSAGE_SIZE 16
#define DISPATCHER_MESSAGE_SIZE_WORDS (DISPATCHER_MESSAGE_SIZE / sizeof(ULONG))

extern TX_QUEUE dispatcher_queue;


typedef enum
{
	EMERGENCY = 0x21, // '!'
    ACK = 0x41, // 'A'
    NACK = 0x42, // 'B'
    UNKNOWN_FUNCTION = 0x43, // 'C'
    HANDSHAKE = 0x44, // 'D'
	LED_TOGGLE = 0x45, // 'E'
	MOTOR_SET_SPEED = 0x46, // 'F'
	MOTOR_STOP = 0x47, // 'G'
	MOTOR_DISABLE = 0x48, // 'H'
	MOTOR_INIT = 0x49, // 'I'
	PID_ENABLE = 0x4A, // 'J'
	PID_DISABLE = 0x4B, // 'K'
	PID_SET_SETPOINT = 0x4C, // 'L'
	PID_SET_SETPOINT_ALL = 0x4D // 'M'
} function_code_t;

typedef enum
{
	led_green = 0x41, // 'A'
	led_red = 0x42, // 'B'
	led_yellow = 0x43 // 'C'
} led_id_t;

typedef struct
{
	uint8_t empty[DISPATCHER_MESSAGE_SIZE - sizeof(uint16_t)]; // Fill the rest of the message with padding
} empty_data_t;

typedef struct
{
	uint8_t led_id;
	uint8_t turn_on;
} led_toggle_data_t;

typedef struct
{
	uint8_t axis;
	uint8_t direction;
	uint8_t speed;
} motor_set_speed_data_t;

typedef struct
{
	uint8_t axis;
	uint16_t setpoint;
} pid_set_setpoint_data_t;

typedef struct
{
	uint16_t setpoints[5];
} pid_set_setpoint_all_data_t;

typedef struct
{
	uint8_t function_code;
	union
	{
		empty_data_t empty_data;
		led_toggle_data_t led_toggle_data;
		motor_set_speed_data_t motor_set_speed_data;
		pid_set_setpoint_data_t pid_set_setpoint_data;
		pid_set_setpoint_all_data_t pid_set_setpoint_all_data;
	} data;
} message_data_t;

_Static_assert(sizeof(message_data_t) == DISPATCHER_MESSAGE_SIZE,
               "message_data_t must match the UDP message size");



VOID dispatcher_thread_entry(ULONG empty);
void emergency_invoke(message_data_t *message);

#endif // DISPATCHER_H
