/*
 * pid.c
 *
 *  Created on: 7 gru 2026
 *      Author: sebaw
 */

#include "pid.h"
#include "motors.h"
#include "main.h"
#include "math.h"
#include "message_sender.h"
#include <stdio.h>

#define PID_AXIS_COUNT 4U // 5th is controlled by Servomotor
#define PID_SETPOINT_COUNT 5U
#define PID_SETPOINT_MAX 0x0FFFU

uint16_t axis_positions[5] = {0};
uint16_t axis_setpoints[5] = {0}; // Desired positions for each axis
int8_t pid_output[4] = {0}; // PID output for each axis, range -100 to 100
float pid_previous_error[4] = {0}; // Previous error for each axis
float pid_integral[4] = {0}; // Integral term for each axis
uint8_t pid_enabled = 0; // Flag to enable or disable PID control
float dT = 0; // Time step for PID calculations, in seconds

float Kp[] = {1, 1, 1, 1}; // Proportional gains for each axis
float Ki[] = {0, 0, 0, 0}; // Integral gains for each axis
float Kd[] = {0, 0, 0, 0}; // Derivative gains for each axis


static void set_motors_speed(void);
static void get_dT(void);
static void pid_calculate_axis(uint8_t axis_index);

void pid_init()
{
	pid_enabled = 1; // Enable PID control by default
	get_dT();
	// @TODO: Initialize PID controller parameters and state variables
}
void pid_calculate()
{
	if(!pid_enabled)
	{
		return; // PID control is disabled, do nothing
	}
	for(uint8_t i = 0; i < 4; i++)
	{
		pid_calculate_axis(i); // Calculate PID output for each axis
	}

	set_motors_speed(); // Set motors speed based on PID output
	// @TODO: Set position of the 5th axis controlled by Servomotor based on PID output or other control logic
}

static void pid_calculate_axis(uint8_t axis_index)
{
	float error = 0;
	float proportional = 0;
	float integral = 0;
	float derivative = 0;
	float output = 0;

	if(axis_index >= 4)
	{
		DEBUG_PRINTF("Invalid axis index: %d\n", axis_index);
		char error_message[32];
		int error_length = snprintf(error_message, sizeof(error_message), "Invalid axis index: %d\n", axis_index);
		if (error_length > 0) send_error_message(error_message, (uint8_t)error_length);
		return; // Invalid axis index, do nothing
	}
	error = (float)axis_setpoints[axis_index] - (float)get_corrected_position(axis_index); // Calculate error for the axis
	proportional = error; // Proportional term is the error itself
	integral = pid_integral[axis_index] + error * dT; // Update integral term
	derivative = (error - pid_previous_error[axis_index]) / dT; // Calculate derivative term
	output = Kp[axis_index] * proportional + Ki[axis_index] * integral + Kd[axis_index] * derivative; // Calculate PID output

	pid_integral[axis_index] = integral; // Store updated integral term
	pid_previous_error[axis_index] = error; // Store current error for next iteration

	pid_output[axis_index] = (int8_t)fmaxf(fminf(output, 100), -100); // Clamp output to range -100 to 100
}

static void set_motors_speed(void)
{
	uint8_t speed = 0;
	uint8_t direction = 0;
	// Set calculated speeds and directions for each axis based on PID output
	for(uint8_t i = 0; i < 4; i++)
	{
		speed = (pid_output[i] >= 0) ? pid_output[i] : (-1) * pid_output[i]; // Get the absolute value of the PID output for speed
		direction = (pid_output[i] >= 0) ? RIGHT : LEFT; // Determine direction based on the sign of the PID output
		motors_set_speed(i, direction, speed); // Set motor speed and direction for each axis
	}
}

void pid_enable()
{
	pid_enabled = 1; // Enable PID control
}
void pid_disable()
{
	pid_enabled = 0; // Disable PID control
}


static void get_dT(void)
{
	uint32_t tim7_clock_hz = 2U * HAL_RCC_GetPCLK1Freq();

	if(tim7_clock_hz == 0U)
	{
		Error_Handler();
		return;
	}

	dT = ((float)(TIM7->PSC + 1U) * (float)(TIM7->ARR + 1U)) /
			(float)tim7_clock_hz;
}

/*
 * Corrected position shifting values to avoid going through the zero point of the encoder
 * Zero point will be set at impossible position of axis, so whole range of movement will be positive values > 0
 * @TODO: Implement position correction logic based on actual sensor readings and calibration data
 */
uint16_t get_corrected_position(uint8_t axis_index)
{
	// Temporary placeholder for position correction logic
	return axis_positions[axis_index]; // Return the current position as a placeholder
}


void pid_set_setpoint(uint32_t axis_index, uint32_t setpoint)
{
	if((axis_index >= PID_SETPOINT_COUNT) || (setpoint > PID_SETPOINT_MAX))
	{
		DEBUG_PRINTF("Invalid PID setpoint: axis %lu, value %lu\n",
				(unsigned long)axis_index, (unsigned long)setpoint);
		char error_message[48];
		int error_length = snprintf(error_message, sizeof(error_message), "Invalid PID setpoint: axis %lu, value %lu\n",
				(unsigned long)axis_index, (unsigned long)setpoint);
		if (error_length > 0) send_error_message(error_message, (uint8_t)error_length);
		return;
	}
	axis_setpoints[axis_index] = (uint16_t)setpoint;
}
void pid_set_setpoint_all(const uint32_t setpoints[5])
{
	for(uint8_t i = 0; i < PID_SETPOINT_COUNT; i++)
	{
		if(setpoints[i] > PID_SETPOINT_MAX)
		{
			DEBUG_PRINTF("Invalid PID setpoint for axis %u: value %lu\n",
					(unsigned int)i, (unsigned long)setpoints[i]);
			char error_message[48];
			int error_length = snprintf(error_message, sizeof(error_message), "Invalid PID setpoint for axis %u: value %lu\n",
					(unsigned int)i, (unsigned long)setpoints[i]);
			if (error_length > 0) send_error_message(error_message, (uint8_t)error_length);
			return;
		}
	}

	for(uint8_t i = 0; i < PID_SETPOINT_COUNT; i++)
	{
		axis_setpoints[i] = (uint16_t)setpoints[i];
	}
}
