#include "symbols.h"

/* pad_getDirectionSubMotion 0x167670, 336 bytes */
/* desc: Returns the motion sub-sequence entry from a table selected by a direction bit and a variant index. */
int pad_getDirectionSubMotion(unsigned short a, unsigned char b)
{
    switch (a) {
    case 0x1:  return g_362fd0[b];
    case 0x2:  return g_362fd0[b + 6];
    case 0x4:  return g_362fd0[b + 12];
    case 0x8:  return g_362fd0[b + 14];
    case 0x10: return g_362fd0[b + 2];
    case 0x20: return g_362fd0[b + 4];
    case 0x40: return g_362fd0[b + 8];
    case 0x80: return g_362fd0[b + 10];
    default:   return g_362fd0[b];
    }
}
