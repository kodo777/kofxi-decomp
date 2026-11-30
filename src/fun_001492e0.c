#include "symbols.h"

extern int actor_runParamLoader(int a, unsigned short idx, short x, short y, int e);

/* bullet_cmdLoadParamType1 0x1492E0, 96 bytes */
/* desc: Script command that, on the first frame, runs parameter loader 1 on the channel chosen by its argument. */
int bullet_cmdLoadParamType1(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        if (*p != 0) {
            actor_runParamLoader(2, 1, 0, 0, (int)q);
        } else {
            actor_runParamLoader(1, 1, 0, 0, (int)q);
        }
    }
    return 1;
}
