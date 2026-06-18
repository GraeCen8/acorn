#include "include/colors.h"
#include "include/io.h"
#include <stdint.h>

int main(void) {
  char *out = "hello world";
  int pos = 0;
  pos = write_to_screen(out, pos);
  char *out2 = "   goodbye";
  pos = write_to_screen(out2, pos);
  return 0;
}
