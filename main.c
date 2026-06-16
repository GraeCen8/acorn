#include "include/colors.h"
#include "include/io.h"
#include <stdint.h>

int main(void) {
  char *out = "hello world";
  write_to_screen(out, 0);
  return 0;
}
