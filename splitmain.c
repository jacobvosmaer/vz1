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
void consume(FILE *f, char *buf, char *expect, int size, char *context) {
  if (fread(buf, 1, size, f) != size)
    errx(-1, "short read while reading %s", context);
  if (memcmp(buf, expect, size))
    errx(-1, "invalid %s", context);
}
void handletone(int i, char *p);
void handleop(int i, char *p);
char header[] = HEADER;
int splitmain(int argc, char **argv) {
  char tone[TONESIZE], op[OPSIZE], buf[1024], *error;
  FILE *f;
  int i, n, channel, dumptype;
  if (f = fopen(argv[1], "rb"), !f)
    err(-1, "open %s", argv[1]);
  consume(f, buf, header, 4, "open header");
  if (channel = fgetc(f), (channel & 0x70) != 0x70)
    err(-1, "invalid channel byte");
  consume(f, buf, "\x70", 1, "open header message type");
  if (dumptype = fgetc(f), dumptype < 0 || dumptype > 2)
    err(-1, "invalid sysex dump type: %d", dumptype);
  consume(f, buf, header + 7, 5, "data header");
  if (channel = fgetc(f), (channel & 0x70) != 0x70)
    err(-1, "invalid channel byte");
  consume(f, buf, "\x74", 1, "data header message type");
  if (dumptype != 1) {
    n = packedsize(sizeof(tone));
    for (i = 0; i < NTONES; i++) {
      if (fread(buf, 1, n, f) != n)
        errx(-1, "short read while reading tone %d", i);
      if (error = unpack(tone, buf, n), error)
        errx(-1, "tone %d: %s", i, error);
      handletone(i, tone);
    }
  }
  if (dumptype > 0) {
    n = packedsize(sizeof(op));
    for (i = 0; i < NOPS; i++) {
      if (fread(buf, 1, n, f) != n)
        errx(-1, "short read while reading operation %d", i);
      if (error = unpack(op, buf, n), error)
        errx(-1, "op %d: %s", i, error);
      handleop(i, op);
    }
  }
  consume(f, buf, "\xf7", 1, "footer");
  return 0;
}
