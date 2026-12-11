/*
 * motors.c
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */
#include "motors.h"
#include "main.h"
#include "message_sender.h"

#define AXIS_1 0U
#define AXIS_2 1U
#define AXIS_3 2U
#define AXIS_4 3U

// @TODO: Check axis to motor mapping based on actual hardware configuration
#define AXIS_1_L_CCR TIM8->CCR3
#define AXIS_1_R_CCR TIM8->CCR4

#define AXIS_2_L_CCR TIM1->CCR1
#define AXIS_2_R_CCR TIM1->CCR2

#define AXIS_3_L_CCR TIM1->CCR3
#define AXIS_3_R_CCR TIM1->CCR4

#define AXIS_4_L_CCR TIM8->CCR1
#define AXIS_4_R_CCR TIM8->CCR2

#define PAUSE_TIME 1U // Time in milliseconds to wait when changing motor direction to avoid H bridge damage

uint32_t arr = 9599; // Will be read later anyway
uint8_t axis_direction[4] = {LEFT, LEFT, LEFT, LEFT}; // Default direction for all axes is LEFT
uint8_t max_speed = 100; // Maximum speed value (0-100)

void motors_init(void)
{
	// Make sure PWM is at 0% duty cycle for all motors at startup
	motors_stop();

	// Start PWM signals for Motors
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_4);


	// All PWM timers must use the same ARR value for proper motor control.
	if (TIM1->ARR != TIM8->ARR)
	{
		DEBUG_PRINTF("Warning: TIM1 and TIM8 ARR values are not equal.\n");
		send_error_message("Warning: TIM1 and TIM8 ARR values are not equal.\n", sizeof("Warning: TIM1 and TIM8 ARR values are not equal.\n") - 1U);
		Error_Handler();
	}
	arr = TIM1->ARR; // Store the auto-reload value for later use in speed calculations
}
void motors_set_speed(uint8_t axis, uint8_t direction, uint8_t speed)
{
	if(speed > 100)
	{
		DEBUG_PRINTF("Error: Speed value out of range (0-100).\n");
		send_error_message("Error: Speed value out of range (0-100).\n", sizeof("Error: Speed value out of range (0-100).\n") - 1U);
		return; // Invalid speed value, do nothing
	}

	if(speed > max_speed)
	{
		// No error as with PID this might happen many times a second, just limit the speed to max_speed
		speed = max_speed; // Limit speed to max_speed
	}

	uint32_t ccr_value = ((arr + 1 )* speed) / 100; // Calculate the CCR value based on the desired speed percentage

	switch(axis)
	{
		case AXIS_1:
			if(direction == LEFT)
			{
				if(axis_direction[AXIS_1] != LEFT)
				{
					// Change direction to LEFT
					AXIS_1_L_CCR = 0; // Stop left motor
					AXIS_1_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_1] = LEFT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_1_L_CCR = ccr_value;
				AXIS_1_R_CCR = 0;
			}
			else if(direction == RIGHT)
			{
				if(axis_direction[AXIS_1] != RIGHT)
				{
					// Change direction to RIGHT
					AXIS_1_L_CCR = 0; // Stop left motor
					AXIS_1_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_1] = RIGHT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_1_L_CCR = 0;
				AXIS_1_R_CCR = ccr_value;
			}
			else 
			{
				DEBUG_PRINTF("Error: Invalid direction value (0-1).\n");
				send_error_message("Error: Invalid direction value (0-1).\n", sizeof("Error: Invalid direction value (0-1).\n") - 1U);
			}
			break;

		case AXIS_2:
			if(direction == LEFT)
			{
				if(axis_direction[AXIS_2] != LEFT)
				{
					// Change direction to LEFT
					AXIS_2_L_CCR = 0; // Stop left motor
					AXIS_2_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_2] = LEFT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_2_L_CCR = ccr_value;
				AXIS_2_R_CCR = 0;
			}
			else if(direction == RIGHT)
			{
				if(axis_direction[AXIS_2] != RIGHT)
				{
					// Change direction to RIGHT
					AXIS_2_L_CCR = 0; // Stop left motor
					AXIS_2_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_2] = RIGHT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_2_L_CCR = 0;
				AXIS_2_R_CCR = ccr_value;
			}
			else 
			{
				DEBUG_PRINTF("Error: Invalid direction value (0-1).\n");
				send_error_message("Error: Invalid direction value (0-1).\n", sizeof("Error: Invalid direction value (0-1).\n") - 1U);
			}
			break;

		case AXIS_3:
			if(direction == LEFT)
			{
				if(axis_direction[AXIS_3] != LEFT)
				{
					// Change direction to LEFT
					AXIS_3_L_CCR = 0; // Stop left motor
					AXIS_3_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_3] = LEFT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_3_L_CCR = ccr_value;
				AXIS_3_R_CCR = 0;
			}
			else if(direction == RIGHT)
			{
				if(axis_direction[AXIS_3] != RIGHT)
				{
					// Change direction to RIGHT
					AXIS_3_L_CCR = 0; // Stop left motor
					AXIS_3_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_3] = RIGHT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_3_L_CCR = 0;
				AXIS_3_R_CCR = ccr_value;
			}
			else 
			{
				DEBUG_PRINTF("Error: Invalid direction value (0-1).\n");
				send_error_message("Error: Invalid direction value (0-1).\n", sizeof("Error: Invalid direction value (0-1).\n") - 1U);
			}
			break;

		case AXIS_4:
			if(direction == LEFT)
			{
				if(axis_direction[AXIS_4] != LEFT)
				{
					// Change direction to LEFT
					AXIS_4_L_CCR = 0; // Stop left motor
					AXIS_4_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_4] = LEFT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_4_L_CCR = ccr_value;
				AXIS_4_R_CCR = 0;
			}
			else if(direction == RIGHT)
			{
				if(axis_direction[AXIS_4] != RIGHT)
				{
					// Change direction to RIGHT
					AXIS_4_L_CCR = 0; // Stop left motor
					AXIS_4_R_CCR = 0; // Stop right motor
					axis_direction[AXIS_4] = RIGHT; // Update direction
					HAL_Delay(PAUSE_TIME); // Wait to make sure H bridges are not damaged by changing direction too quickly
				}
				AXIS_4_L_CCR = 0;
				AXIS_4_R_CCR = ccr_value;
			}
			else
			{
				DEBUG_PRINTF("Error: Invalid direction value (0-1).\n");
				send_error_message("Error: Invalid direction value (0-1).\n", sizeof("Error: Invalid direction value (0-1).\n") - 1U);
			}
			break;
			default:
				DEBUG_PRINTF("Error: Invalid axis value (0-3).\n");
				send_error_message("Error: Invalid axis value (0-3).\n", sizeof("Error: Invalid axis value (0-3).\n") - 1U);
				break;
	}
}

void motors_stop()
{
	AXIS_1_L_CCR = 0;
	AXIS_1_R_CCR = 0;
	AXIS_2_L_CCR = 0;
	AXIS_2_R_CCR = 0;
	AXIS_3_L_CCR = 0;
	AXIS_3_R_CCR = 0;
	AXIS_4_L_CCR = 0;
	AXIS_4_R_CCR = 0;
}


void motors_disable()
{
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_4);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_2);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_3);
	HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_4);
}

void motors_set_max_speed(uint8_t speed)
{
	if(speed > 100)
	{
		DEBUG_PRINTF("Error: Max speed value out of range (0-100).\n");
		send_error_message("Error: Max speed value out of range (0-100).\n", sizeof("Error: Max speed value out of range (0-100).\n") - 1U);
		return; // Invalid speed value, do nothing
	}
	max_speed = speed;
}
