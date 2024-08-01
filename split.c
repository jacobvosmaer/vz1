/* VZ-1 sysex splitter */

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
  enum {
    NTONES = 64,
    NOPS = 64,
    TONENAME = 322,
    OPNAME = 1,
    NAMESIZE = 12,
    TONESIZE = 336,
    OPSIZE = 100
  };
  char tone[TONESIZE], op[OPSIZE], buf[1024],
      header[] = "\xf0\x44\x03\x00\x70\x70\x02\xf7\xf0\x44\x03\x00\x70\x74",
      footer[] = "\xf7\xf0\x44\x03\x00\x70\x71\xf7", *error;
  int i, n, dosplit = argc == 2 && !strcmp(argv[1], "-f");

  consume(buf, header, sizeof(header) - 1, "header");

  if (!dosplit)
    puts("-- Tones ---");
  n = packedsize(sizeof(tone));
  for (i = 0; i < NTONES; i++) {
    if (fread(buf, 1, n, stdin) != n)
      errx(-1, "short read while reading tone %d", i);
    if (error = unpack(tone, buf, n), error)
      errx(-1, "tone %d: %s", i, error);
    if (dosplit)
      writefile(buf, n, 'N', i, tone + TONENAME);
    else
      printf("%.12s\n", tone + TONENAME);
  }

  if (!dosplit)
    puts("-- OpMem ---");
  n = packedsize(sizeof(op));
  for (i = 0; i < NOPS; i++) {
    if (fread(buf, 1, n, stdin) != n)
      errx(-1, "short read while reading operation %d", i);
    if (error = unpack(op, buf, n), error)
      errx(-1, "op %d: %s", i, error);
    if (dosplit)
      writefile(buf, n, 'O', i, op + OPNAME);
    else
      printf("%.12s\n", op + OPNAME);
  }

  consume(buf, footer, sizeof(footer) - 1, "footer");
}
