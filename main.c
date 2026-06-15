#include "colors.h"
#include <stdint.h>

#define FRAMEBUFFER 0xB8000

void wCharToBuffer(uint8_t letter, uint16_t row, uint16_t col, uint8_t fg_col,
                   uint8_t bg_col) {
  volatile uint16_t *framebuffer = (volatile uint16_t *)FRAMEBUFFER;

  uint16_t letter_buffer = (0x00FF & letter);
  uint16_t bg_col_buffer = (0x000F & bg_col) << 12;
  uint16_t fg_col_buffer = (0x00F & fg_col) << 8;
  uint32_t out = letter_buffer | fg_col_buffer | bg_col_buffer;
  framebuffer[col + row * 80] = out;
}

int main(void) {
  for (int j = 0; j < 80; j++) {
    for (int i = 0; i < 25; i++) {
      wCharToBuffer(' ', i, j, GREEN, MAGENTA);
    }
  }
  return 0;
}
