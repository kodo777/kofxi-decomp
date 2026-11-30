#include "symbols.h"

/* desc: Returns whether the actor has the allow flag for the given move's attribute class. */
int actor_hasMoveAttrAllowFlag(char *p, unsigned short a1, unsigned char flag) {
  unsigned char t = actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), a1) & 0xF0;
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
