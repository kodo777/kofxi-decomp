#include "symbols.h"

extern void FUN_00171ad0(int a);

/* side_clearStats 0x33A5F0, 256 bytes */
void side_clearStats(void)
{
    int i, j;
    int *p = (int *)g_sides;   /* int view of Side: p[25..47], p[48..71], p[80..82]; p += 146 is one Side */
    int *q;

    for (i = 0; i < 4; i++) {
        FUN_00171ad0(i);
        p[25] = 0;
        p[26] = 0;
        p[27] = 0;
        p[30] = 0;
        p[80] = 0;
        p[28] = 0;
        p[31] = 0;
        p[81] = 0;
        p[29] = 0;
        p[32] = 0;
        p[82] = 0;
        p[36] = 0;
        p[42] = 0;
        p[37] = 0;
        p[43] = 0;
        p[38] = 0;
        p[44] = 0;
        p[39] = 0;
        p[45] = 0;
        p[40] = 0;
        p[46] = 0;
        p[41] = 0;
        p[47] = 0;
        j = 0;
        q = p;
        for (; j < 16; j += 8) {
            q[48] = 0;
            q[64] = 0;
            q[49] = 0;
            q[65] = 0;
            q[50] = 0;
            q[66] = 0;
            q[51] = 0;
            q[67] = 0;
            q[52] = 0;
            q[68] = 0;
            q[53] = 0;
            q[69] = 0;
            q[54] = 0;
            q[70] = 0;
            q[55] = 0;
            q[71] = 0;
            q += 8;
        }
        p += 146;
    }
}
