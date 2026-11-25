#include "symbols.h"

extern unsigned char FUN_0014d580(short *p);
extern unsigned char FUN_0014d2a0(unsigned short *p);

/* FUN_0014db80 0x14DB80, 208 bytes */
unsigned int FUN_0014db80(unsigned int a, void **pp)
{
    unsigned int t = FUN_0014d580((short *)*pp);
    unsigned char r = 0;
    r += FUN_0014d2a0((unsigned short *)*pp);
    if (t != 0) {
        t = (unsigned char)(t - 1);
    }
    switch ((unsigned char)t) {
    case 2:
        r += (unsigned char)((unsigned char)t * 5 + 3);
        break;
    case 1:
        r += (unsigned char)((unsigned char)t * 5);
        break;
    case 0:
        break;
    }
    return (a & ~0xFFF) | (r | 0x600);
}
