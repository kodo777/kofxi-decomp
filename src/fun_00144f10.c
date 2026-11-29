#include "symbols.h"

extern float rand_unitFloat(void);

/* bullet_cmdJumpRandom 0x144F10, 304 bytes */
/* desc: Script command that picks one of four jump targets at random using byte weights out of 256. */
int bullet_cmdJumpRandom(unsigned short *p, char *o)
{
    unsigned short v[4];
    unsigned short w[4];
    unsigned short t;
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
    t = 256.0f * rand_unitFloat();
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
