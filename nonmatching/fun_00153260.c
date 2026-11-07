/* NON-MATCHING best attempt: best 95.7%: instructions identical, only register allocation differs (target keeps n/i/p0/&buf in t1/t3/t0/t2, ours in a0/a1/v1/a7); tried decl order, post-incr, hoisted locals */
#include "symbols.h"

extern unsigned short g_stageH;

/* FUN_00153260 0x153260, 224 bytes */
int FUN_00153260(int a, short *p, int c)
{
    unsigned short *e = (unsigned short *)FUN_00152ae0(1);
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
        if (p[0] >= x0 && x1 >= p[0] && p[1] >= g_stageH - buf[a] - c)
            return 1;
    }
    return 0;
}
