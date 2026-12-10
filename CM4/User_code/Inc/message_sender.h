/*
 * message_sender.h
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#ifndef INC_MESSAGE_SENDER_H_
#define INC_MESSAGE_SENDER_H_

#include "stdint.h"

#ifdef DEBUG
#define DEBUG_SEND_INFO_MESSAGE(...) send_info_message(__VA_ARGS__)
#else
#define DEBUG_SEND_INFO_MESSAGE(...) ((void)0)
#endif

void send_info_message(const char *text, uint8_t length);
void send_error_message(const char *text, uint8_t length);

#endif /* INC_MESSAGE_SENDER_H_ */
