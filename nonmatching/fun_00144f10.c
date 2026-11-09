/* NON-MATCHING best attempt: best 97.3%: regs match; target has an extra andi 0xffff after the float->u16 convert join and no trailing nop after the loop. Tried t as u16/int, explicit casts, for vs do-while, extra u32 temp */
#include "symbols.h"

extern float rand_unitFloat(void);

/* FUN_00144f10 0x144F10, 304 bytes */
int FUN_00144f10(unsigned short *p, char *o)
{
    unsigned short v[4];
    unsigned short w[4];
    unsigned short t;
    unsigned int u;
    unsigned short i;
    unsigned short sum;

    v[0] = p[0];
    v[1] = p[1];
    v[2] = p[2];
    v[3] = p[3];
    w[0] = (p[4] >> 8) & 0xff;
    w[1] = p[4] & 0xff;
    w[2] = (p[5] >> 8) & 0xff;
    w[3] = p[5] & 0xff;
    u = (unsigned short)(unsigned int)(256.0f * rand_unitFloat());
    t = u;
    sum = 0;
    i = 0;
    do {
        sum += w[i];
        if (sum >= (unsigned short)t) break;
        i++;
    } while (i < 4);
    *(unsigned short *)(o + 0xf2) = v[i & 3];
    return 6;
}
