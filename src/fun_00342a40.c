#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00342a40 0x342A40, 176 bytes */
unsigned char FUN_00342a40(unsigned char *p, unsigned char a, unsigned short f)
{
    unsigned char b = a;
    if (f & 0x10) {
        a = p[b * 4];
    } else if (f & 0x40) {
        a = p[b * 4 + 1];
    }
    if (f & 0x20) {
        a = p[a * 4 + 2];
    } else if (f & 0x80) {
        a = p[a * 4 + 3];
    }
    if (a != b) {
        FUN_0014e3f0(0x125, 0);
    }
    return a;
}
