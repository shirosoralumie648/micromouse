#ifndef __MOUSE_DEBUG_H
#define __MOUSE_DEBUG_H

#include <stdint.h>

#include "Mouse_Config.h"

void mouse_debug_dump_map(const uint8_t map[MAZETYPE][MAZETYPE]);
void mouse_debug_dump_state(uint8_t task, int8_t x, int8_t y, uint8_t dir);
void mouse_debug_dump_sensors(const uint16_t ir[4], float battery_v);

void uart_sendchar(unsigned char ch);
void SendBlook(void);
void Sendmap(void);
void SendStr(uint8_t *s);

#endif
