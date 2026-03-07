/* vzsplit.c: split VZ-1 sysex dump into separete files */
#include "vz1.h"
#include <err.h>
#include <stdio.h>
#include <string.h>
int splitmain(int argc, char **argv);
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
void handletone(int i, char *p) {
  writefile(p, TONESIZE, 'T', i, p + TONENAME);
}
void handleop(int i, char *p) { writefile(p, OPSIZE, 'O', i, p + OPNAME); }
int main(int argc, char **argv) {
  if (argc != 2) {
    fputs("Usage: vzsplit SYSEXFILE\n", stderr);
    return 1;
  }
  return splitmain(argc, argv);
}
