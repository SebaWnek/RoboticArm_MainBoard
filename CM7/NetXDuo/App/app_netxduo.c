/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    app_netxduo.c
 * @author  MCD Application Team
 * @brief   NetXDuo applicative file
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
#include "app_netxduo.h"

/* Private includes ----------------------------------------------------------*/
#include "nxd_dhcp_client.h"
/* USER CODE BEGIN Includes */
#include "main.h"
#include "sntp_service.h"
#include "udp.h"
#include "dispatcher.h"
#include "string.h"
#include "string_send.h"
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UDP_SERVER_PORT 8000U
#define UDP_SOCKET_QUEUE_DEPTH 8U

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TX_THREAD      NxAppThread;
NX_PACKET_POOL NxAppPool;
NX_IP          NetXDuoEthIpInstance;
TX_SEMAPHORE   DHCPSemaphore;
NX_DHCP        DHCPClient;
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
static VOID nx_app_thread_entry (ULONG thread_input);
static VOID ip_address_change_notify_callback(NX_IP *ip_instance, VOID *ptr);
/* USER CODE BEGIN PFP */
static inline void Printf_IP_Address(ULONG ip_address);
/* USER CODE END PFP */

/**
  * @brief  Application NetXDuo Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT MX_NetXDuo_Init(VOID *memory_ptr)
{
  UINT ret = NX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  CHAR *pointer;

  /* USER CODE BEGIN MX_NetXDuo_MEM_POOL */
  /* USER CODE END MX_NetXDuo_MEM_POOL */

  /* USER CODE BEGIN 0 */

  /* USER CODE END 0 */

  /* Initialize the NetXDuo system. */
  nx_system_initialize();

    /* Allocate the memory for packet_pool.  */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, NX_APP_PACKET_POOL_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Create the Packet pool to be used for packet allocation,
   * If extra NX_PACKET are to be used the NX_APP_PACKET_POOL_SIZE should be increased
   */
  ret = nx_packet_pool_create(&NxAppPool, "NetXDuo App Pool", DEFAULT_PAYLOAD_SIZE, pointer, NX_APP_PACKET_POOL_SIZE);

  if (ret != NX_SUCCESS)
  {
    return NX_POOL_ERROR;
  }

    /* Allocate the memory for Ip_Instance */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, Nx_IP_INSTANCE_THREAD_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

   /* Create the main NX_IP instance */
  ret = nx_ip_create(&NetXDuoEthIpInstance, "NetX Ip instance", NX_APP_DEFAULT_IP_ADDRESS, NX_APP_DEFAULT_NET_MASK, &NxAppPool, nx_stm32_eth_driver,
                     pointer, Nx_IP_INSTANCE_THREAD_SIZE, NX_APP_INSTANCE_PRIORITY);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

    /* Allocate the memory for ARP */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, DEFAULT_ARP_CACHE_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Enable the ARP protocol and provide the ARP cache size for the IP instance */

  /* USER CODE BEGIN ARP_Protocol_Initialization */

  /* USER CODE END ARP_Protocol_Initialization */

  ret = nx_arp_enable(&NetXDuoEthIpInstance, (VOID *)pointer, DEFAULT_ARP_CACHE_SIZE);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

  /* Enable the ICMP */

  /* USER CODE BEGIN ICMP_Protocol_Initialization */

  /* USER CODE END ICMP_Protocol_Initialization */

  ret = nx_icmp_enable(&NetXDuoEthIpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

  /* Enable TCP Protocol */

  /* USER CODE BEGIN TCP_Protocol_Initialization */

  /* USER CODE END TCP_Protocol_Initialization */

  ret = nx_tcp_enable(&NetXDuoEthIpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

  /* Enable the UDP protocol required for  DHCP communication */

  /* USER CODE BEGIN UDP_Protocol_Initialization */

  /* USER CODE END UDP_Protocol_Initialization */

  ret = nx_udp_enable(&NetXDuoEthIpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

   /* Allocate the memory for main thread   */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, NX_APP_THREAD_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Create the main thread */
  ret = tx_thread_create(&NxAppThread, "NetXDuo App thread", nx_app_thread_entry , 0, pointer, NX_APP_THREAD_STACK_SIZE,
                         NX_APP_THREAD_PRIORITY, NX_APP_THREAD_PRIORITY, TX_NO_TIME_SLICE, TX_AUTO_START);

  if (ret != TX_SUCCESS)
  {
    return TX_THREAD_ERROR;
  }

  /* Create the DHCP client */

  /* USER CODE BEGIN DHCP_Protocol_Initialization */

  /* USER CODE END DHCP_Protocol_Initialization */

  ret = nx_dhcp_create(&DHCPClient, &NetXDuoEthIpInstance, "DHCP Client");

  if (ret != NX_SUCCESS)
  {
    return NX_DHCP_ERROR;
  }

  /* set DHCP notification callback  */
  tx_semaphore_create(&DHCPSemaphore, "DHCP Semaphore", 0);

  /* USER CODE BEGIN MX_NetXDuo_Init */
  /* USER CODE END MX_NetXDuo_Init */

  return ret;
}

/**
* @brief  ip address change callback.
* @param ip_instance: NX_IP instance
* @param ptr: user data
* @retval none
*/
static VOID ip_address_change_notify_callback(NX_IP *ip_instance, VOID *ptr)
{
  /* USER CODE BEGIN ip_address_change_notify_callback */
	NX_PARAMETER_NOT_USED(ip_instance);
	NX_PARAMETER_NOT_USED(ptr);

	/* Wake the app thread; it checks the current address after the notification. */
	tx_semaphore_put(&DHCPSemaphore);
  /* USER CODE END ip_address_change_notify_callback */
}

/**
* @brief  Main thread entry.
* @param thread_input: ULONG user argument used by the thread entry
* @retval none
*/
static VOID nx_app_thread_entry (ULONG thread_input)
{
  /* USER CODE BEGIN Nx_App_Thread_Entry 0 */
  /* USER CODE END Nx_App_Thread_Entry 0 */

  UINT ret = NX_SUCCESS;

  /* USER CODE BEGIN Nx_App_Thread_Entry 1 */
	/*
	 * CubeMX's generated semaphore wait below is unconditional. Seed the
	 * semaphore so the app can poll the IP address after DHCP is started,
	 * instead of depending on the address-change notification to wake it.
	 */
	ret = tx_semaphore_put(&DHCPSemaphore);
	if (ret != TX_SUCCESS)
	{
		DEBUG_PRINTF("Could not release DHCP startup wait: %u\n", ret);
		return;
	}
  /* USER CODE END Nx_App_Thread_Entry 1 */

  /* register the IP address change callback */
  ret = nx_ip_address_change_notify(&NetXDuoEthIpInstance, ip_address_change_notify_callback, NULL);
  if (ret != NX_SUCCESS)
  {
    /* USER CODE BEGIN IP address change callback error */
		DEBUG_PRINTF("IP address callback registration failed: %u\n", ret);
		return;
    /* USER CODE END IP address change callback error */
  }

  /* start the DHCP client */
  ret = nx_dhcp_start(&DHCPClient);
  if (ret != NX_SUCCESS)
  {
    /* USER CODE BEGIN DHCP client start error */
		DEBUG_PRINTF("DHCP client start failed: %u\n", ret);
		return;
    /* USER CODE END DHCP client start error */
  }
  printf("Looking for DHCP server ..\n");
  /* wait until an IP address is ready */
  if(tx_semaphore_get(&DHCPSemaphore, TX_WAIT_FOREVER) != TX_SUCCESS)
  {
    /* USER CODE BEGIN DHCPSemaphore get error */
		DEBUG_PRINTF("Failed waiting for DHCP address notification\n");
		return;
    /* USER CODE END DHCPSemaphore get error */
  }

  /* USER CODE BEGIN Nx_App_Thread_Entry 2 */
	ULONG ip_address;
	ULONG network_mask;
	NX_PACKET *packet;
	ULONG packet_length = 0U;
	ULONG dhcp_wait_seconds = 0U;
	ULONG sender_ip;
	UINT sender_port;

	DEBUG_PRINTF("Polling for DHCP address...\n");
	DEBUG_SEND_INFO_MESSAGE("Polling for DHCP address...\n", sizeof("Polling for DHCP address...\n") - 1U);
	for (;;)
	{
		ret = nx_ip_address_get(&NetXDuoEthIpInstance, &ip_address, &network_mask);
		if (ret != NX_SUCCESS)
		{
			DEBUG_PRINTF("Could not read DHCP address: %u\n", ret);
			return;
		}

		if (ip_address != IP_ADDRESS(0, 0, 0, 0))
		{
			break;
		}

		tx_thread_sleep(TX_TIMER_TICKS_PER_SECOND);
		dhcp_wait_seconds++;
		if ((dhcp_wait_seconds % 5U) == 0U)
		{
			DEBUG_PRINTF("Still waiting for DHCP lease (%lu s)\n", dhcp_wait_seconds);
			DEBUG_SEND_INFO_MESSAGE("Still waiting for DHCP lease\n", sizeof("Still waiting for DHCP lease\n") - 1U);
		}
	}

	DEBUG_PRINTF("DHCP address acquired: ");
	DEBUG_SEND_INFO_MESSAGE("DHCP address acquired: ", sizeof("DHCP address acquired: ") - 1U);
	Printf_IP_Address(ip_address);

	ret = UserCode_SNTP_Start(&NetXDuoEthIpInstance, &NxAppPool);
	if (ret != NX_SUCCESS)
	{
		DEBUG_PRINTF("SNTP startup failed; RTC will remain unsynchronized: %u\n", ret);
	}

	ret = nx_udp_socket_create(&NetXDuoEthIpInstance,
							   &udp_socket,
							   "UDP Server Socket",
							   NX_IP_NORMAL,
							   NX_FRAGMENT_OKAY,
							   NX_IP_TIME_TO_LIVE,
							   UDP_SOCKET_QUEUE_DEPTH);
	if (ret != NX_SUCCESS)
	{
		DEBUG_PRINTF("UDP socket creation failed: %u\n", ret);
		return;
	}

	ret = nx_udp_socket_bind(&udp_socket, UDP_SERVER_PORT, TX_WAIT_FOREVER);
	if (ret != NX_SUCCESS)
	{
		DEBUG_PRINTF("UDP socket bind failed: %u\n", ret);
		nx_udp_socket_delete(&udp_socket);
		return;
	}

	DEBUG_PRINTF("UDP server listening on port %u\n", UDP_SERVER_PORT);
	DEBUG_SEND_INFO_MESSAGE("UDP server listening\n", sizeof("UDP server listening\n") - 1U);

	while (1)
	{
		ret = nx_udp_socket_receive(&udp_socket, &packet, TX_WAIT_FOREVER);

		if (ret != NX_SUCCESS)
		{
			DEBUG_PRINTF("UDP receive failed: %u\n", ret);
			continue;
		}

		if (saved_destination_available == 0U)
		{
			ret = nx_udp_source_extract(packet, &sender_ip, &sender_port);
			if (ret == NX_SUCCESS)
			{
				saved_destination_ip = sender_ip;
				saved_destination_port = sender_port;
				/* Set last so readers that see this flag also see the stored endpoint. */
				saved_destination_available = 1U;
				DEBUG_PRINTF("Captured UDP peer %lu.%lu.%lu.%lu:%u\n",
							 (sender_ip >> 24) & 0xFFU,
							 (sender_ip >> 16) & 0xFFU,
							 (sender_ip >> 8) & 0xFFU,
							 sender_ip & 0xFFU,
							 sender_port);
				DEBUG_SEND_INFO_MESSAGE("Captured UDP peer\n", sizeof("Captured UDP peer\n") - 1U);
			}
			else
			{
				DEBUG_PRINTF("Could not extract UDP peer: %u\n", ret);
			}
		}

		if (ret == NX_SUCCESS)
		{
			ret = nx_packet_length_get(packet, &packet_length);
			if (ret != NX_SUCCESS)
			{
				DEBUG_PRINTF("UDP packet length query failed: %u\n", ret);
				send_error_message("UDP packet length query failed\n", sizeof("UDP packet length query failed\n") - 1U);
			}
			else if (packet_length == 0U)
			{
				DEBUG_PRINTF("Received empty UDP packet\n");
				send_error_message("Received empty UDP packet\n", sizeof("Received empty UDP packet\n") - 1U);
				// Sent NACK to indicate that the packet was empty and not processed.
				Udp_Send((const uint8_t[]){NACK}, 1U);
			}
			else
			{
				message_data_t message_data = {0};
				DEBUG_PRINTF("UDP packet received (%lu bytes)\n", packet_length);
				DEBUG_SEND_INFO_MESSAGE("UDP packet received\n", sizeof("UDP packet received\n") - 1U);
				uint8_t function_code = packet->nx_packet_prepend_ptr[0];

				if (packet_length > sizeof message_data)
				{
					DEBUG_PRINTF("UDP message too long: %lu\n", packet_length);
					send_error_message("UDP message too long\n", sizeof("UDP message too long\n") - 1U);
				}
				else
				{
					memcpy(&message_data, packet->nx_packet_prepend_ptr, packet_length);

					// Emergency messages bypass the dispatcher queue but retain the same layout.
					if (message_data.emergency_flag != 0U)
					{
						emergency_invoke(&message_data);
					}

					else
					{
						ret = tx_queue_send(&dispatcher_queue, &message_data, TX_NO_WAIT);
						if (ret != TX_SUCCESS)
						{
							DEBUG_PRINTF("Dispatcher queue send failed: %u\n", ret);
							send_error_message("Dispatcher queue send failed\n", sizeof("Dispatcher queue send failed\n") - 1U);
						}
					}
				}

				// Acknowledge the packet by sending a reply to the sender.
				// Two-byte ACK: marker 'A', then the acknowledged function code.
				uint8_t reply[2] = {ACK, function_code};
				reply[1] = packet->nx_packet_prepend_ptr[0];
				ret = Udp_Send(reply, sizeof(reply));
				if (ret != NX_SUCCESS)
				{
					DEBUG_PRINTF("UDP ACK send failed: %u\n", ret);
				}
			}
		}
		else
		{
			DEBUG_PRINTF("UDP packet length query failed: %u\n", ret);
		}
		nx_packet_release(packet);
	}
  /* USER CODE END Nx_App_Thread_Entry 2 */

}
/* USER CODE BEGIN 2 */
static inline void Printf_IP_Address(ULONG ip_address)
{
	DEBUG_PRINTF("IP Address: %lu.%lu.%lu.%lu\n",
				 (ip_address >> 24) & 0xFF,
				 (ip_address >> 16) & 0xFF,
				 (ip_address >> 8) & 0xFF,
				 ip_address & 0xFF);
#ifdef DEBUG
	char info_message[32];
	int info_length = snprintf(info_message, sizeof(info_message), "IP Address: %lu.%lu.%lu.%lu\n",
							 (ip_address >> 24) & 0xFF, (ip_address >> 16) & 0xFF,
							 (ip_address >> 8) & 0xFF, ip_address & 0xFF);
	if (info_length > 0) DEBUG_SEND_INFO_MESSAGE(info_message, (size_t)info_length);
#endif
}
/* USER CODE END 2 */
