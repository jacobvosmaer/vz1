#ifndef VZ1_H
#define VZ1_H

enum {
  NTONES = 64,
  NOPS = 64,
  TONENAME = 322,
  OPNAME = 1,
  NAMESIZE = 12,
  TONESIZE = 336,
  OPSIZE = 100
};

#define HEADER "\xf0\x44\x03\x00\x70\x70\x02\xf7\xf0\x44\x03\x00\x70\x74"
#define FOOTER "\xf7\xf0\x44\x03\x00\x70\x71\xf7"

#endif
