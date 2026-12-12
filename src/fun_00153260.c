#include "symbols.h"


/* FUN_00153260 0x153260, 224 bytes */
int FUN_00153260(int a, short *p, int c)
{
    unsigned short *e = (unsigned short *)stage_getParamSection(1);
    unsigned short buf[2];
    int i;
    int n;

    n = *e++;
    for (i = 0; i < n; i++) {
        unsigned short x0 = e[0];
        unsigned short x1 = e[1];
        buf[0] = e[2];
        buf[1] = e[3];
        e += 4;
        if (x0 <= p[0] && p[0] <= x1 && p[1] >= g_stage.h - buf[a] - c)
            return 1;
    }
    return 0;
}
