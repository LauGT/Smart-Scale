#ifndef _APP_LPUSART1_H
#define _APP_LPUSART1_H
#include "main.h"

void hex_to_keynames(const char* hex, uint16_t *key_codes, uint8_t *key_count);
void Parse_DZCstring(const char *received_str);
#endif

