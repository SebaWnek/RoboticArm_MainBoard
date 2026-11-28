#include "udp.h"
#include "main.h"
#include "dispatcher.h"

NX_UDP_SOCKET udp_socket;
ULONG saved_destination_ip = 0U;
UINT saved_destination_port = 0U;
uint8_t saved_destination_available = 0U;


// Send UDP packet to the stored destination
UINT Udp_Send(const uint8_t *data, ULONG length)
{
    if (saved_destination_available == 0U)
    {
        return NX_NOT_SUCCESSFUL;
    }

    /* Snapshot the endpoint so one send uses a consistent IP/port pair. */
    ULONG destination_ip = saved_destination_ip;
    UINT destination_port = saved_destination_port;
    return Udp_SendToServer(data, length, destination_ip, destination_port);
}

// Send UDP packet to a specific destination
UINT Udp_SendToServer(const uint8_t *data,
                      ULONG length,
                      ULONG destination_ip,
                      UINT destination_port)
{
    UINT ret;
    NX_PACKET *tx_packet = NX_NULL;

    if ((data == NX_NULL) && (length != 0U))
    {
        return NX_INVALID_PARAMETERS;
    }

    ret = nx_packet_allocate(&NxAppPool, &tx_packet, NX_UDP_PACKET, TX_WAIT_FOREVER);
    if (ret == NX_SUCCESS)
    {
      ret = nx_packet_data_append(tx_packet,
                                  (VOID *)data,
                                  length,
                                  &NxAppPool,
                                  TX_WAIT_FOREVER);
      if (ret == NX_SUCCESS)
      {
        ret = nx_udp_socket_send(&udp_socket,
                                 tx_packet,
                                 destination_ip,
                                 destination_port);
        if (ret == NX_SUCCESS)
        {
          tx_packet = NX_NULL; /* Ownership passes to NetX on successful send. */
        }
      }

      if (tx_packet != NX_NULL)
      {
        nx_packet_release(tx_packet);
      }
    }

    if (ret == NX_SUCCESS)
    {
        DEBUG_PRINTF("UDP packet sent to %lu.%lu.%lu.%lu:%u\n",
                     (destination_ip >> 24) & 0xFFU,
                     (destination_ip >> 16) & 0xFFU,
                     (destination_ip >> 8) & 0xFFU,
                     destination_ip & 0xFFU,
                     destination_port);
    }
    else
    {
        DEBUG_PRINTF("UDP packet send failed: %u\n", ret);
    }

    return ret;
}


