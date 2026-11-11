#include "symbols.h"

extern unsigned char FUN_00164b90(unsigned short, unsigned char, unsigned short);

int FUN_00166670(char *p, unsigned short a1, unsigned char flag) {
  unsigned char t = FUN_00164b90(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), a1) & 0xF0;
  if (flag & 1) {
    if (*(unsigned char *) (p + 0x281) & 0x20) return 1;
  } else switch (t) {
  case 0x00: if (*(unsigned char *) (p + 0x282) & 0x01) return 1; break;
  case 0x10: if (*(unsigned char *) (p + 0x282) & 0x02) return 1; break;
  case 0x20: if (*(unsigned char *) (p + 0x282) & 0x04) return 1; break;
  case 0x30: if (*(unsigned char *) (p + 0x282) & 0x08) return 1; break;
  case 0x40: if (*(unsigned char *) (p + 0x282) & 0x10) return 1; break;
  case 0x50: if (*(unsigned char *) (p + 0x282) & 0x20) return 1; break;
  case 0x60: if (*(unsigned char *) (p + 0x282) & 0x40) return 1; break;
  case 0x70: if (*(unsigned char *) (p + 0x282) & 0x80) return 1; break;
  }
  return 0;
}
