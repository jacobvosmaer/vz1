/* amble: add VZ-1 sysex preample and postamble */

#include "vz1.h"
#include <err.h>
#include <stdio.h>

int main(void) {
  int c;
  fwrite(header, 1, sizeof(header) - 1, stdout);
  while (c = getchar(), c != EOF)
    putchar(c);
  fwrite(footer, 1, sizeof(footer) - 1, stdout);
}
