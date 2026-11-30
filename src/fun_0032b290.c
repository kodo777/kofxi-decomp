#include "symbols.h"

extern float rand_gameUnitFloat(void);

/* obj_scriptOpJumpRandom 0x32B290, 304 bytes */
/* desc: Script opcode that requests one of four scripts chosen at random by weight. */
int obj_scriptOpJumpRandom(unsigned short *p, char *o)
{
    unsigned short v[4];
    unsigned short w[4];
    unsigned short i, t, sum;
    v[0] = p[0];
    v[1] = p[1];
    v[2] = p[2];
    v[3] = p[3];
    w[0] = (p[4] >> 8) & 0xff;
    w[1] = p[4] & 0xff;
    w[2] = (p[5] >> 8) & 0xff;
    w[3] = p[5] & 0xff;
    t = (unsigned short)(256.0f * rand_gameUnitFloat());
    sum = 0;
    i = 0;
    do {
        sum += w[i];
        if (sum >= t) break;
        i++;
    } while (i < 4);
    *(unsigned short *)(o + 0x88) = v[i & 3];
    return 6;
}
