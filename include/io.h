#pragma once

#include <stdint.h> 


#define FRAMEBUFFER 0xB8000
#define CRTC_CMD_PORT 0x3D4
#define CRTC_DATA_PORT 0x3D5
#define CURSOR_POS_HIGH_BYTE_CMD 0x0E
#define CURSOR_POS_LOW_BYTE_CMD 0x0F
#define SCREEN_START_POS_HIGH_BYTE_CMD 0x0C
#define SCREEN_START_POS_LOW_BYTE_CMD 0x0D

void wCharToBuffer(uint8_t letter, uint16_t row, uint16_t col, uint8_t fg_col,
                   uint8_t bg_col);
void move_cursor(uint16_t pos); 
void scroll(uint16_t row);
uint16_t write_to_screen(const char *buf, uint16_t pos);
