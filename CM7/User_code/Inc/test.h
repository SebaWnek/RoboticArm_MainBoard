#ifndef TEST_H
#define TEST_H

#include "tx_api.h"
#include "udp_protocol.h"

VOID LedTest(ULONG empty);
void led_toggle(message_data_t *message);

#endif // TEST_H
