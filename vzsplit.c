/* VZ-1 sysex splitter */
#include "vz1.h"
#include <err.h>
#include <stdio.h>
#include <string.h>
#define assert(x)                                                              \
  if (!(x))                                                                    \
  __builtin_trap()
char *unpack(char *out, char *in, int size) {
  int sum = 0, i, temp;
  assert((size % 2) && size > 0);
  for (i = 0; i < size - 1; i++) {
    if (in[i] & 0xf0)
      return "invalid sysex: expected nybble";
    if (i % 2) {
      *out = temp | in[i];
      sum = (sum + *out) & 0x7f;
      out++;
    } else {
      temp = in[i] << 4;
    }
  }
  if (in[size - 1] != ((0x80 - sum) & 0x7f))
    return "bad checksum";
  return 0;
}
int packedsize(int n) { return 2 * n + 1; }
void consume(char *buf, char *expect, int size, char *context) {
  if (fread(buf, 1, size, stdin) != size)
    errx(-1, "short read while reading %s", context);
  if (memcmp(buf, expect, size))
    errx(-1, "invalid %s", context);
}
void writefile(char *buf, int n, char type, int idx, char *name) {
  char filename[17], *c;
  FILE *file;
  snprintf(filename, sizeof(filename), "%c%02d-%.12s", type, idx, name);
  for (c = filename; *c; c++)
    if (strchr("/:", *c)) /* replace bad filename characters */
      *c = '_';
  if (file = fopen(filename, "w"), !file)
    err(-1, "open split file %s", filename);
  if (fwrite(buf, 1, n, file) != n)
    err(-1, "write split file %s", filename);
  if (fclose(file))
    err(-1, "close split file %s", filename);
}
int main(int argc, char **argv) {
  char tone[TONESIZE], op[OPSIZE], buf[1024], *error;
  int i, n, channel, dumptype, dolist = argc == 2 && !strcmp(argv[1], "-l");
  consume(buf, header, 4, "open header");
  if (channel = getchar(), (channel & 0x70) != 0x70)
    err(-1, "invalid channel byte");
  consume(buf, "\x70", 1, "open header message type");
  if (dumptype = getchar(), dumptype < 0 || dumptype > 2)
    err(-1, "invalid sysex dump type: %d", dumptype);
  consume(buf, header + 7, 5, "data header");
  if (channel = getchar(), (channel & 0x70) != 0x70)
    err(-1, "invalid channel byte");
  consume(buf, "\x74", 1, "data header message type");
  if (dumptype != 1) {
    if (dolist)
      puts("-- Tones ---");
    n = packedsize(sizeof(tone));
    for (i = 0; i < NTONES; i++) {
      if (fread(buf, 1, n, stdin) != n)
        errx(-1, "short read while reading tone %d", i);
      if (error = unpack(tone, buf, n), error)
        errx(-1, "tone %d: %s", i, error);
      if (dolist)
        printf("%.12s\n", tone + TONENAME);
      else
        writefile(tone, sizeof(tone), 'T', i, tone + TONENAME);
    }
  }
  if (dumptype > 0) {
    if (dolist)
      puts("-- OpMem ---");
    n = packedsize(sizeof(op));
    for (i = 0; i < NOPS; i++) {
      if (fread(buf, 1, n, stdin) != n)
        errx(-1, "short read while reading operation %d", i);
      if (error = unpack(op, buf, n), error)
        errx(-1, "op %d: %s", i, error);
      if (dolist)
        printf("%.12s\n", op + OPNAME);
      else
        writefile(op, sizeof(op), 'O', i, op + OPNAME);
    }
  }
  consume(buf, "\xf7", 1, "footer");
}
