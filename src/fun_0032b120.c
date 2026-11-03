#include "symbols.h"

typedef struct {
    char pad0[0x234];
    int f234;
    char pad1[0x274 - 0x238];
    unsigned char f274;
} S32b120;

/* FUN_0032b120 0x32B120, 64 bytes */
int FUN_0032b120(int a0, S32b120 *p)
{
    if (p->f274 & 4) {
        p->f234 = a0;
        p->f274 &= 0xFB;
        p->f274 |= 2;
    } else {
        p->f274 &= 0xFD;
    }
    return 0x10;
}
