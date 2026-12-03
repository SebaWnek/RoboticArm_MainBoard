/*
 * servos.c
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#include "servos.h"
#include "main.h"

void servos_init(void)
{
	/* Start PWM signals for Servos */
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);
}
