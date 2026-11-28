#ifndef UDP_H
#define UDP_H

#include <stdint.h>
#include "nx_api.h"

extern ULONG saved_destination_ip;
extern UINT saved_destination_port;
extern uint8_t saved_destination_available;
extern NX_UDP_SOCKET udp_socket;
extern NX_PACKET_POOL NxAppPool;

/* Send to the first peer captured by the UDP receive loop. */
UINT Udp_Send(const uint8_t *data, ULONG length);
/* Send to an explicit IPv4 address and UDP port. */
UINT Udp_SendToServer(const uint8_t *data, ULONG length,
                      ULONG destination_ip, UINT destination_port);

#endif // UDP_H
