#ifndef STRING_SEND_H
#define STRING_SEND_H

#include <stddef.h>
#include <stdint.h>

void send_text_message(uint8_t function_code, const char *text, size_t length);

#endif /* STRING_SEND_H */
