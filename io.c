#include "include/io.h"
#include "include/asm.h"
#include "include/colors.h"
#include <stdint.h>

inline void wCharToBuffer(uint8_t letter, uint16_t row, uint16_t col,
                          uint8_t fg_col, uint8_t bg_col) {
  volatile uint16_t *framebuffer = (volatile uint16_t *)FRAMEBUFFER;

  uint16_t letter_buffer = (0x00FF & letter);
  uint16_t bg_col_buffer = (0x000F & bg_col) << 12;
  uint16_t fg_col_buffer = (0x00F & fg_col) << 8;
  uint32_t out = letter_buffer | fg_col_buffer | bg_col_buffer;
  framebuffer[col + row * 80] = out;
}

void move_cursor(uint16_t pos) {
  uint16_t pos_low_byte = pos & 0x00FF;
  uint16_t pos_high_byte = (pos >> 8) & 0x00FF;

  outb(CRTC_CMD_PORT, CURSOR_POS_HIGH_BYTE_CMD);
  outb(CRTC_DATA_PORT, pos_high_byte);
  outb(CRTC_CMD_PORT, CURSOR_POS_LOW_BYTE_CMD);
  outb(CRTC_DATA_PORT, pos_low_byte);
}

void scroll(uint16_t row) {
  uint16_t pos = 80 * row;
  uint16_t pos_low_byte = pos & 0x00FF;
  uint16_t pos_high_byte = (pos >> 8) & 0x00FF;
  outb(CRTC_CMD_PORT, SCREEN_START_POS_HIGH_BYTE_CMD);
  outb(CRTC_DATA_PORT, pos_high_byte);
  outb(CRTC_CMD_PORT, SCREEN_START_POS_LOW_BYTE_CMD);
  outb(CRTC_DATA_PORT, pos_low_byte);
}

uint16_t write_to_screen(const char *buf, uint16_t pos) {
  int i = pos; 
  for (; buf[i] != '\0'; i++) {
    wCharToBuffer(buf[i], (int)i / 80, i % 80, WHITE, BLACK);
  }
  return pos + i;
}
