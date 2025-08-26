/* vzjoin: join VZ patches into sysex dump */
#include "vz1.h"
#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void usage(void) {
  fputs("Usage: vzjoin vc|op|vc+op CHANNEL FILE FILE ....\n", stderr);
  exit(1);
}
unsigned char buf[TONESIZE + 1];
#define NOPT 2
int main(int argc, char **argv) {
  int i, channel;
  if (argc < 2)
    usage();
  if (!strcmp(argv[1], "vc") && argc == 1 + NOPT + 64)
    header[6] = 0;
  else if (!strcmp(argv[1], "op") && argc == 1 + NOPT + 64)
    header[6] = 1;
  else if (!strcmp(argv[1], "vc+op") && argc == 1 + NOPT + 128)
    header[6] = 2;
  else
    usage();
  if (channel = atoi(argv[2]), channel < 1 || channel > 16)
    errx(-1, "invalid MIDI channel: %d", channel);
  header[4] = header[12] = footer[5] = 0x70 + channel - 1;
  fwrite(header, 1, sizeof(header) - 1, stdout);
  for (i = 1 + NOPT; i < argc; i++) {
    int n, expect, j, sum;
    FILE *f = fopen(argv[i], "rb");
    if (!f)
      err(-1, "open %s", argv[i]);
    expect = header[6] == 0 || (header[6] == 2 && i < 1 + NOPT + 64) ? TONESIZE
                                                                     : OPSIZE;
    if (n = fread(buf, 1, sizeof(buf), f), n != expect)
      errx(-1, "wrong file size");
    for (j = 0, sum = 0; j < n; j++) {
      putchar(buf[j] >> 4);
      putchar(buf[j] & 0x0f);
      sum = (sum + buf[j]) & 0x7f;
    }
    putchar((0x80 - sum) & 0x7f);
    if (fclose(f))
      err(-1, "fclose %s", argv[i]);
  }
  fwrite(footer, 1, sizeof(footer) - 1, stdout);
}
