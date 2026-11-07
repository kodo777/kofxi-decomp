/* NON-MATCHING best attempt: best 68.3%: target does s0=pp reuse as r (andi s0 directly from addu), extra andi v1/v0 in ours, if-chain beql layout differs; tried uchar/int masks, switch vs if-chain */
#include "symbols.h"

extern int FUN_0014d580(short *p);
extern int FUN_0014d2a0(unsigned short *p);

/* FUN_0014db80 0x14DB80, 208 bytes */
unsigned int FUN_0014db80(unsigned int a, void **pp)
{
    unsigned char t = FUN_0014d580((short *)*pp);
    unsigned char r = 0;
    r += FUN_0014d2a0((unsigned short *)*pp);
    if (t != 0) {
        t = t - 1;
    }
    if (t == 0) {
    } else if (t == 1) {
        r += (unsigned char)(t * 5);
    } else if (t == 2) {
        r += (unsigned char)(t * 5 + 3);
    }
    return (a & ~0xFFF) | (r | 0x600);
}
