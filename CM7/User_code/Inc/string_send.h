#ifndef STRING_SEND_H
#define STRING_SEND_H

#include <stddef.h>
#include <stdint.h>

#ifdef DEBUG
#define DEBUG_SEND_INFO_MESSAGE(...) send_info_message(__VA_ARGS__)
#else
#define DEBUG_SEND_INFO_MESSAGE(...) ((void)0)
#endif

void send_text_message(uint8_t function_code, const char *text, size_t length);
void send_info_message(const char *text, size_t length);
void send_error_message(const char *text, size_t length);

#endif /* STRING_SEND_H */
