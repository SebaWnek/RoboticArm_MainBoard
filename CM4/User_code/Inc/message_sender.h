/*
 * message_sender.h
 *
 *  Created on: 2 gru 2026
 *      Author: sebaw
 */

#ifndef INC_MESSAGE_SENDER_H_
#define INC_MESSAGE_SENDER_H_

#include "stdint.h"

void send_info_to_pc(const char *text, uint8_t length);
void send_error_to_pc(const char *text, uint8_t length);

#endif /* INC_MESSAGE_SENDER_H_ */
