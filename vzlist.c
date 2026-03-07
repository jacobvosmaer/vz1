/* vzlist: list contents of VZ-1 sysex dump */
#include "vz1.h"
#include <stdio.h>
int splitmain(int argc, char **argv);
void handletone(int i, char *p) {
  if (!i)
    puts("-- Tones ---");
  printf("%.12s\n", p + TONENAME);
}
void handleop(int i, char *p) {
  if (!i)
    puts("-- OpMem ---");
  printf("%.12s\n", p + OPNAME);
}
int main(int argc, char **argv) {
  if (argc != 2) {
    fputs("Usage: vzlist SYSEXFILE\n", stderr);
    return 1;
  }
  return splitmain(argc, argv);
}
