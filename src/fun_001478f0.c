#include "symbols.h"

extern void bullet_createFromCommand(unsigned short a, unsigned short b, unsigned short c, short d, short e, unsigned short f, void *g);

/* bullet_cmdCreateRandomBullet 0x1478F0, 432 bytes */
/* desc: Script command that creates one of two bullets at a random position within the stored spawn area. */
int bullet_cmdCreateRandomBullet(unsigned short *p, unsigned char *q)
{
    unsigned short x[8];
    int i;
    unsigned short a, b;
    int d, e;
    if (q[0x438] & 2) {
        x[6] = p[0];
        x[4] = p[1];
        x[2] = p[2];
        x[0] = p[3];
        x[7] = p[4];
        x[5] = p[5];
        x[3] = p[6];
        x[1] = p[7];
        i = 2.0f * rand_unitFloat();
        a = g_415ccc;
        d = 2.0f * (a * rand_unitFloat());
        d -= a;
        b = g_415cce;
        e = 2.0f * (b * rand_unitFloat());
        e -= b;
        bullet_createFromCommand(x[i + 6], x[i + 4], x[i + 2],
                     g_415cc8 + d, g_415cca + e, x[i], q);
    }
    return 8;
}
