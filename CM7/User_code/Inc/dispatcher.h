#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "tx_api.h"
#include "udp_protocol.h"

#define DISPATCHER_MESSAGE_SIZE_WORDS (UDP_PROTOCOL_MESSAGE_SIZE / sizeof(ULONG))

_Static_assert((UDP_PROTOCOL_MESSAGE_SIZE % sizeof(ULONG)) == 0U,
               "UDP messages must fit an integral number of ThreadX queue words");

extern TX_QUEUE dispatcher_queue;

VOID dispatcher_thread_entry(ULONG empty);
void emergency_invoke(message_data_t *message);

#endif // DISPATCHER_H
