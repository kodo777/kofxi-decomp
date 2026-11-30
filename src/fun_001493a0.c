#include "symbols.h"

extern int actor_runParamLoader(int a, int b, unsigned short x, unsigned short y, int e);

/* bullet_cmdLoadParamType4 0x1493a0, 96 bytes */
/* desc: Script command that, on the first frame, runs parameter loader 4 with two values on the chosen channel. */
int bullet_cmdLoadParamType4(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        unsigned short x = p[1];
        unsigned short y = p[2];
        if (*p != 0) {
            actor_runParamLoader(2, 4, x, y, (int)q);
        } else {
            actor_runParamLoader(1, 4, x, y, (int)q);
        }
    }
    return 3;
}
