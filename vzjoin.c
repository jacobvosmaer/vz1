/* amble: add VZ-1 sysex preample and postamble */
#include "vz1.h"
#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void usage(void) {
  fputs("Usage: amble vc|op|vc+op\n", stderr);
  exit(1);
}
int main(int argc, char **argv) {
  int c;
  if (argc != 2)
    usage();
  if (!strcmp(argv[1], "vc"))
    header[6] = 0;
  else if (!strcmp(argv[1], "op"))
    header[6] = 1;
  else if (!strcmp(argv[1], "vc+op"))
    header[6] = 2;
  else
    usage();
  fwrite(header, 1, sizeof(header) - 1, stdout);
  while (c = getchar(), c != EOF)
    putchar(c);
  fwrite(footer, 1, sizeof(footer) - 1, stdout);
}
