/*
 * inverse_kinematics.c
 *
 *  Created on: 10 gru 2026
 *      Author: sebaw
 */

#include "kinematics.h"
#include "main.h"
#include "math.h"
#include "telemetry.h"
#include "tx_api.h"
#include "pid.h"
#include "string_send.h"

#define DEVIATION_THRESHOLD 0.05 // later can be changed to a parameter, but for now it's a constant
#define ORIENTATION_DEVIATION_THRESHOLD (5.0 * M_PI / 180.0)
#define MEDIUM_DEVIATION_THRESHOLD 0.03
#define MEDIUM_ORIENTATION_DEVIATION_THRESHOLD (3.0 * M_PI / 180.0)
#define FINE_DEVIATION_THRESHOLD 0.01
#define FINE_ORIENTATION_DEVIATION_THRESHOLD (1.0 * M_PI / 180.0)
#define L1 0.25
#define L2 1.00
#define L3 1.20
#define L4 0.10

ULONG event_flags;
uint16_t current_angles[5] = {0};
uint16_t target_angles[5] = {0};
double current_position[3] = {0};
double current_orientation[2] = {0};
double target_position[3] = {0};
double target_orientation[2] = {0};

static void angles_from_int(uint16_t angles_int[5], double angles_double[5]);
static void angles_to_int(uint16_t angles_int[5], double angles_double[5]);
static void calculate_forward_kinematics(void);
static void calculate_inverse_kinematics(void);
static uint8_t kinematics_target_reached(kinematics_precision_t precision);
static uint8_t validate_position(const kinematics_set_target_position_data_t *target);

void kinematics_init(void)
{
	// Initialize the kinematics event flags to allow processing
	tx_event_flags_set(&kinematics_event_flags, 0x01, TX_OR);
}

static void angles_from_int(uint16_t angles_int[5], double angles_double[5])
{
	double conversion_factor = 2 * M_PI / 0xFFFU;
	double offset = M_PI;
	for (int i = 0; i < 5; i++)
	{
		angles_double[i] = angles_int[i] * conversion_factor - offset;
	}
}

static void angles_to_int(uint16_t angles_int[5], double angles_double[5])
{
	double conversion_factor = 2 * M_PI / 0xFFFU;
	double offset = M_PI;
	for (int i = 0; i < 5; i++)
	{
		angles_int[i] = (uint16_t)((angles_double[i] + offset) / conversion_factor);
	}

}

static void calculate_forward_kinematics(void)
{
	double angles[5];
	angles_from_int(current_angles, angles);

	/* No need for P0, P1, P2, P3 since we only need the end effector position and orientation
	double P0[3] = {0, 0, 0};
	double P1[3] = {0, 0, L1};
	double P2[3] = {L2 * cos(angles[0]) * sin(angles[1]),
					L2 * sin(angles[0]) * sin(angles[1]),
					L1 + L2 * cos(angles[1])};
	double P3[3] = {cos(angles[0]) * (L3 * sin(angles[1] + angles[2]) + L2 * sin(angles[1])),
					sin(angles[0]) * (L3 * sin(angles[1] + angles[2]) + L2 * sin(angles[1])),
					L1 + L3 * cos(angles[1] + angles[2]) + L2 * cos(angles[1])};
	*/
	double P4[3] = {cos(angles[0]) * (L4 * sin(angles[1] + angles[2] + angles[3]) + L3 * sin(angles[1] + angles[2]) + L2 * sin(angles[1])),
					sin(angles[0]) * (L4 * sin(angles[1] + angles[2] + angles[3]) + L3 * sin(angles[1] + angles[2]) + L2 * sin(angles[1])),
					L1 + L4 * cos(angles[1] + angles[2] + angles[3]) + L3 * cos(angles[1] + angles[2]) + L2 * cos(angles[1])};
	double pitch = angles[1] + angles[2] + angles[3] - M_PI / 2;
	// Angle 5 is just set by servo, so we assume target is the same as current
	double roll = angles[4];
	current_position[0] = P4[0];
	current_position[1] = P4[1];
	current_position[2] = P4[2];
	current_orientation[0] = pitch;
	current_orientation[1] = roll;
}

static void calculate_inverse_kinematics(void)
{
	double r = sqrt(target_position[0] * target_position[0] + target_position[1] * target_position[1]) - L4 * cos(target_orientation[0]);
	double h = target_position[2] - L1 + L4 * sin(target_orientation[0]);
	double d2 = r * r + h * h;
	double c = (d2 - L2 * L2 - L3 * L3) / (2 * L2 * L3);
	double gamma = acos(c);
	double psi = atan2(r, h);
	double delta = atan2(L3 * sin(gamma), L2 + L3 * cos(gamma));
	double theta1 = atan2(target_position[1], target_position[0]);
	double theta2 = psi - delta;
	double theta3 = gamma;
	double theta4 = target_orientation[0] - theta2 - theta3 + M_PI / 2;
	double theta5 = target_orientation[1]; // Assuming roll is directly set by servo
	double angles[5] = {theta1, theta2, theta3, theta4, theta5};
	angles_to_int(target_angles, angles);
}

void set_target_position(double position[3], double orientation[2])
{
	for (int i = 0; i < 3; i++)
	{
		target_position[i] = position[i];
	}
	for (int i = 0; i < 2; i++)
	{
		target_orientation[i] = orientation[i];
	}
}
void set_current_angles(uint32_t angles[5])
{
	for (int i = 0; i < 5; i++)
	{
		current_angles[i] = (uint16_t)angles[i];
	}
	UINT ret = tx_semaphore_ceiling_put(&kinematics_semaphore, 1);
	// We ignore TX_CEILING_EXCEEDED because it means the semaphore is already at its ceiling, which is fine in this context.
	if(ret != TX_SUCCESS && ret != TX_CEILING_EXCEEDED)
	{
		DEBUG_PRINTF("Kinematics semaphore put failed: %u\n", ret);
		send_error_message("Kinematics semaphore put failed\n",
				sizeof("Kinematics semaphore put failed\n") - 1U);
	}
}
void get_current_position(double position[3], double orientation[2])
{
	calculate_forward_kinematics();
	for (int i = 0; i < 3; i++)
	{
		position[i] = current_position[i];
	}
	for (int i = 0; i < 2; i++)
	{
		orientation[i] = current_orientation[i];
	}
}
void get_target_angles(uint16_t angles[5])
{
	calculate_inverse_kinematics();
	for (int i = 0; i < 5; i++)
	{
		angles[i] = target_angles[i];
	}
}
double get_deviation_position(void)
{
	double dx = current_position[0] - target_position[0];
	double dy = current_position[1] - target_position[1];
	double dz = current_position[2] - target_position[2];
	double deviation = sqrt(dx * dx + dy * dy + dz * dz);
	return deviation;
}

double get_deviation_angle(void)
{
	double pitch_deviation = fabs(remainder(current_orientation[0] - target_orientation[0], 2.0 * M_PI));
	double roll_deviation = fabs(remainder(current_orientation[1] - target_orientation[1], 2.0 * M_PI));
	return fmax(pitch_deviation, roll_deviation);
}

static uint8_t kinematics_target_reached(kinematics_precision_t precision)
{
	double deviation_threshold;
	double orientation_deviation_threshold;
	switch (precision)
	{
		case KINEMATICS_PRECISION_COARSE:
			deviation_threshold = DEVIATION_THRESHOLD;
			orientation_deviation_threshold = ORIENTATION_DEVIATION_THRESHOLD;
			break;
		case KINEMATICS_PRECISION_MEDIUM:
			deviation_threshold = MEDIUM_DEVIATION_THRESHOLD;
			orientation_deviation_threshold = MEDIUM_ORIENTATION_DEVIATION_THRESHOLD;
			break;
		case KINEMATICS_PRECISION_FINE:
			deviation_threshold = FINE_DEVIATION_THRESHOLD;
			orientation_deviation_threshold = FINE_ORIENTATION_DEVIATION_THRESHOLD;
			break;
		default:
			DEBUG_PRINTF("Unknown kinematics precision: %lu\n", (unsigned long)precision);
			send_error_message("Unknown kinematics precision; target dropped\n",
					sizeof("Unknown kinematics precision; target dropped\n") - 1U);
			break;
	}
	calculate_forward_kinematics();
	if ((get_deviation_position() < deviation_threshold) &&
		(get_deviation_angle() < orientation_deviation_threshold))
	{
		return 1U;
	}
	return 0U;
}

VOID kinematics_thread_entry(ULONG empty)
{
	kinematics_set_target_position_data_t data;
	kinematics_init(); // Initialize kinematics module
	while (1)
	{
		tx_event_flags_get(&kinematics_event_flags, 0x01, TX_OR, &event_flags, TX_WAIT_FOREVER);
		memset(&data, 0, sizeof(data));
		tx_queue_receive(&kinematics_queue, &data, TX_WAIT_FOREVER);
		tx_event_flags_get(&kinematics_event_flags, 0x01, TX_OR, &event_flags, TX_WAIT_FOREVER);
		target_position[0] = data.position[0];
		target_position[1] = data.position[1];
		target_position[2] = data.position[2];
		target_orientation[0] = data.orientation[0];
		target_orientation[1] = data.orientation[1];
		calculate_inverse_kinematics();
		pid_set_setpoint_all_from_kinematics(target_angles);
		while (1)
		{
			tx_event_flags_get(&kinematics_event_flags, 0x01, TX_OR, &event_flags, TX_WAIT_FOREVER);
			if (kinematics_target_reached(data.precision))
			{
				break;
			}
			tx_semaphore_get(&kinematics_semaphore, TX_WAIT_FOREVER);
		}
	}
}

void kinematics_set_target_position(message_data_t *message)
{
	kinematics_set_target_position_data_t data = message->data.kinematics_set_target_position_data;
	if (!validate_position(&data))
	{
		DEBUG_PRINTF("Invalid target position received\n");
		send_error_message("Invalid target position\n", sizeof("Invalid target position\n") - 1U);
		return;
	}

	UINT status = tx_queue_send(&kinematics_queue, &data, TX_NO_WAIT);
	if (status == TX_QUEUE_FULL)
	{
		DEBUG_PRINTF("Kinematics target queue full; point dropped\n");
		send_error_message("Kinematics target queue full; point dropped\n",
				sizeof("Kinematics target queue full; point dropped\n") - 1U);
	}
	else if (status != TX_SUCCESS)
	{
		DEBUG_PRINTF("Kinematics target queue send failed: %u\n", status);
		send_error_message("Kinematics target queue send failed\n",
				sizeof("Kinematics target queue send failed\n") - 1U);
	}
}


static uint8_t validate_position(const kinematics_set_target_position_data_t *target)
{
	(void)target;
	// @TODO: Implement validation logic for the position and orientation values.
	return 1; // For now, always return valid
}

void kinematics_stop(void)
{
	tx_event_flags_set(&kinematics_event_flags, 0x00, TX_AND);
}

void kinematics_start(void)
{
	tx_event_flags_set(&kinematics_event_flags, 0x01, TX_OR);
}

