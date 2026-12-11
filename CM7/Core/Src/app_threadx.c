/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/* Includes ------------------------------------------------------------------*/
#include "app_threadx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "main.h"
#include "stdio.h"
#include "test.h"
#include "dispatcher.h"
#include "ipc.h"
#include "kinematics.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LED_THREAD_STACK_SIZE 512
#define DISPATCHER_QUEUE_COUNT 32U
#define DISPATCHER_QUEUE_SIZE (UDP_PROTOCOL_MESSAGE_SIZE * DISPATCHER_QUEUE_COUNT)
#define DISPATCHER_THREAD_STACK_SIZE 1024
#define IPC_THREAD_STACK_SIZE 512
#define KINEMATICS_THREAD_STACK_SIZE 512
#define KINEMATICS_QUEUE_COUNT 1024U
#define KINEMATICS_MESSAGE_SIZE sizeof(kinematics_set_target_position_data_t)
#define KINEMATICS_MESSAGE_SIZE_WORDS (KINEMATICS_MESSAGE_SIZE / sizeof(ULONG))
#define KINEMATICS_QUEUE_SIZE (KINEMATICS_MESSAGE_SIZE * KINEMATICS_QUEUE_COUNT)

_Static_assert((KINEMATICS_MESSAGE_SIZE % sizeof(ULONG)) == 0U,
               "Kinematics messages must fit an integral number of ThreadX queue words");

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
TX_THREAD led_thread;
TX_THREAD dispatcher_thread;
TX_THREAD ipc_thread;
TX_THREAD kinematics_thread;
TX_QUEUE dispatcher_queue;
TX_QUEUE kinematics_queue;
TX_SEMAPHORE kinematics_semaphore;
TX_SEMAPHORE ipc_semaphore;
TX_EVENT_FLAGS_GROUP kinematics_event_flags;
ULONG dispatcher_queue_buffer[DISPATCHER_QUEUE_SIZE / sizeof(ULONG)];
ULONG kinematics_queue_buffer[KINEMATICS_MESSAGE_SIZE_WORDS * KINEMATICS_QUEUE_COUNT];
uint8_t led_thread_stack[LED_THREAD_STACK_SIZE];
uint8_t dispatcher_thread_stack[DISPATCHER_THREAD_STACK_SIZE];
uint8_t ipc_thread_stack[IPC_THREAD_STACK_SIZE];
uint8_t kinematics_thread_stack[KINEMATICS_THREAD_STACK_SIZE];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief  Application ThreadX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT App_ThreadX_Init(VOID *memory_ptr)
{
  UINT ret = TX_SUCCESS;
  /* USER CODE BEGIN App_ThreadX_MEM_POOL */

  /* USER CODE END App_ThreadX_MEM_POOL */

  /* USER CODE BEGIN App_ThreadX_Init */
  ret = tx_event_flags_create(&kinematics_event_flags, "Kinematics Event Flags");
  if (ret != TX_SUCCESS)
  {
	return ret;
  }

  ret = tx_semaphore_create(&ipc_semaphore, "IPC Semaphore", 0);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }
  HAL_HSEM_ActivateNotification(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_10));

  ret = tx_semaphore_create(&kinematics_semaphore, "Kinematics Semaphore", 0);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  ret = tx_queue_create(&dispatcher_queue,
		  	  	  	  	"Dispatcher Queue",
						DISPATCHER_MESSAGE_SIZE_WORDS,
						dispatcher_queue_buffer,
						DISPATCHER_QUEUE_SIZE);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  ret = tx_queue_create(&kinematics_queue,
		  	  	  	  	"Kinematics Queue",
						KINEMATICS_MESSAGE_SIZE_WORDS,
						kinematics_queue_buffer,
						KINEMATICS_QUEUE_SIZE);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  ret = tx_thread_create(&led_thread,			// Thread pointer
		  				"LED Thread",			// Thread name
						LedTest,				// Thread entry function
						0,						// Thread input parameter
						led_thread_stack,		// Thread stack start address
						LED_THREAD_STACK_SIZE,	// Thread stack size
						15,						// Thread priority
						15,						// Preemption threshold
						1,						// Time slice
						TX_AUTO_START);			// Auto start the thread
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  ret = tx_thread_create(&dispatcher_thread,
		  				"Dispatcher Thread",
						dispatcher_thread_entry,
						0,
						dispatcher_thread_stack,
						DISPATCHER_THREAD_STACK_SIZE,
						8,
						8,
						1,
						TX_AUTO_START);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  ret = tx_thread_create(&ipc_thread,
		  				"IPC Thread",
						IPC_Thread,
						0,
						ipc_thread_stack,
						IPC_THREAD_STACK_SIZE,
						6,
						6,
						1,
						TX_AUTO_START);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  ret = tx_thread_create(&kinematics_thread,
		  				"Kinematics Thread",
						kinematics_thread_entry,
						0,
						kinematics_thread_stack,
						KINEMATICS_THREAD_STACK_SIZE,
						7,
						7,
						1,
						TX_AUTO_START);
  if (ret != TX_SUCCESS)
  {
    return ret;
  }

  /* USER CODE END App_ThreadX_Init */

  return ret;
}

  /**
  * @brief  Function that implements the kernel's initialization.
  * @param  None
  * @retval None
  */
void MX_ThreadX_Init(void)
{
  /* USER CODE BEGIN  Before_Kernel_Start */

  /* USER CODE END  Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN  Kernel_Start_Error */

  /* USER CODE END  Kernel_Start_Error */
}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
