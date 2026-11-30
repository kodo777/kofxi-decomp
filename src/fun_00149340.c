#include "symbols.h"

extern int actor_runParamLoader(int a, int b, unsigned short x, short y, int e);

/* bullet_cmdLoadParamVelAccel 0x149340, 96 bytes */
/* desc: Script command that, on the first frame, runs parameter loader 3 with one value on the chosen channel. */
int bullet_cmdLoadParamVelAccel(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        unsigned short x = p[1];
        if (*p != 0) {
            actor_runParamLoader(2, 3, x, 0, (int)q);
        } else {
            actor_runParamLoader(1, 3, x, 0, (int)q);
        }
    }
    return 2;
}
