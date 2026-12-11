#ifndef UDP_PROTOCOL_H
#define UDP_PROTOCOL_H

#include <stddef.h>
#include <stdint.h>

#define UDP_PROTOCOL_MESSAGE_SIZE 68U
#define UDP_PROTOCOL_HEADER_SIZE 4U
#define UDP_PROTOCOL_TEXT_SIZE 64U
#define UDP_PROTOCOL_EMERGENCY_FLAG 1U

typedef enum
{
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
	PID_SET_SETPOINT_ALL = 0x4D, // 'M'
	TELEMETRY = 0x4E, // 'N'
	INFO_MESSAGE = 0x4F, // 'O'
	ERROR_MESSAGE = 0x50, // 'P'
	KINEMATICS_SET_TARGET_POSITION = 0x51, // 'Q'
	MOTORS_SET_MAX_SPEED = 0x52, // 'R'
	KINEMATICS_STOP = 0x53, // 'S'
	KINEMATICS_START = 0x54 // 'T'
} function_code_t;

typedef enum
{
	led_green = 0x41, // 'A'
	led_red = 0x42, // 'B'
	led_yellow = 0x43 // 'C'
} led_id_t;

typedef struct
{
	uint8_t padding[UDP_PROTOCOL_MESSAGE_SIZE - UDP_PROTOCOL_HEADER_SIZE];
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
	uint16_t axis_positions[5];
	float current_position[3];
	float current_orientation[2];
	float target_position[3];
	float target_orientation[2];
	// @TODO: Expand when more data available
} telemetry_data_t;

typedef struct
{
	char text[UDP_PROTOCOL_TEXT_SIZE];
} info_message_data_t;

typedef struct
{
	char text[UDP_PROTOCOL_TEXT_SIZE];
} error_message_data_t;

typedef enum
{
	KINEMATICS_PRECISION_COARSE = 0U,
	KINEMATICS_PRECISION_MEDIUM = 1U,
	KINEMATICS_PRECISION_FINE = 2U
} kinematics_precision_t;

typedef struct
{
	float position[3];
	float orientation[2];
	kinematics_precision_t precision;
} kinematics_set_target_position_data_t;

typedef struct
{
	uint8_t speed;
} motors_set_max_speed_data_t;

typedef struct
{
	uint8_t function_code;
	uint8_t emergency_flag;
	uint8_t reserved[UDP_PROTOCOL_HEADER_SIZE - 2U];
	union
	{
		empty_data_t empty_data;
		led_toggle_data_t led_toggle_data;
		motor_set_speed_data_t motor_set_speed_data;
		pid_set_setpoint_data_t pid_set_setpoint_data;
		pid_set_setpoint_all_data_t pid_set_setpoint_all_data;
		telemetry_data_t telemetry_data;
		info_message_data_t info_message_data;
		error_message_data_t error_message_data;
		kinematics_set_target_position_data_t kinematics_set_target_position_data;
		motors_set_max_speed_data_t motors_set_max_speed_data;
	} data;
} message_data_t;

_Static_assert(sizeof(kinematics_set_target_position_data_t) == 24U,
               "kinematics payload must contain five floats and one precision value");
_Static_assert(sizeof(message_data_t) == UDP_PROTOCOL_MESSAGE_SIZE,
               "message_data_t must match the UDP protocol message size");
_Static_assert(offsetof(message_data_t, function_code) == 0U,
               "function_code must be the first message byte");
_Static_assert(offsetof(message_data_t, emergency_flag) == 1U,
               "emergency_flag must be the second message byte");
_Static_assert(offsetof(message_data_t, data) == UDP_PROTOCOL_HEADER_SIZE,
               "message payload must follow the complete header");

#endif /* UDP_PROTOCOL_H */
