/* VZ-1 sysex splitter */

#include <err.h>
#include <stdio.h>
#include <string.h>

#define assert(x)                                                              \
  if (!(x))                                                                    \
  __builtin_trap()

int unpack(char *out, char *in, int size) {
  int sum = 0, i, temp;
  assert(!(size % 2));
  for (i = 0; i < size; i++) {
    if (i % 2) {
      *out = temp | in[i];
      sum = (sum + *out) & 0x7f;
      out++;
    } else {
      temp = in[i] << 4;
    }
  }
  return (0x80 - sum) & 0x7f;
}

int packedsize(int n) { return 2 * n + 1; }

void consume(char *buf, char *expect, int size, char *context) {
  if (fread(buf, 1, size, stdin) != size)
    errx(-1, "short read while reading %s", context);
  if (memcmp(buf, expect, size))
    errx(-1, "invalid %s", context);
}

int main(void) {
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
      footer[] = "\xf7\xf0\x44\x03\x00\x70\x71\xf7";
  int i, sum;

  consume(buf, header, sizeof(header) - 1, "header");

  puts("-- Tones ---");
  for (i = 0; i < NTONES; i++) {
    if (fread(buf, 1, packedsize(sizeof(tone)), stdin) !=
        packedsize(sizeof(tone)))
      errx(-1, "short read while reading tone %d", i);
    if (sum = unpack(tone, buf, packedsize(sizeof(tone)) - 1),
        sum != buf[packedsize(sizeof(tone)) - 1])
      errx(-1, "tone %d: expected checksum %#02x, got %#02x", i,
           buf[packedsize(sizeof(tone)) - 1], sum);
    fwrite(tone + TONENAME, 1, NAMESIZE, stdout);
    putchar('\n');
  }

  puts("-- OpMem ---");
  for (i = 0; i < NOPS; i++) {
    if (fread(buf, 1, packedsize(sizeof(op)), stdin) != packedsize(sizeof(op)))
      errx(-1, "short read while reading operation %d", i);
    if (sum = unpack(op, buf, packedsize(sizeof(op)) - 1),
        sum != buf[packedsize(sizeof(op)) - 1])
      errx(-1, "op %d: expected checksum %#02x, got %#02x", i,
           buf[packedsize(sizeof(op)) - 1], sum);
    fwrite(op + OPNAME, 1, NAMESIZE, stdout);
    putchar('\n');
  }

  consume(buf, footer, sizeof(footer) - 1, "footer");
}
