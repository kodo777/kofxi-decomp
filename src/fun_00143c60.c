#include "symbols.h"

extern void FUN_003046e0(int col, int z, float *v, int n, float a, float b);
extern int *side_getOpponentPointTask(int);

/* bullet_cmdSetOpponentRangeBranchX 0x143c60, 384 bytes */
/* desc: Script command that arms the opponent X-range branch with its arguments and draws the range rectangle when the debug flag
 * is on. */
int bullet_cmdSetOpponentRangeBranchX(unsigned short *p, char *obj)
{
    short d;
    short e;
    *(int *)(obj + 0x470) |= 1;
    *(unsigned short **)(obj + 0x478) = p;
    d = (short)(p[1] * *(float *)(obj + 0x90));
    side_getOpponentPointTask(*(int *)(obj + 0xdc));
    if (*(unsigned char *)(obj + 0x8c) & 2) {
        e = *(short *)obj + d;
    } else {
        e = *(short *)obj - d;
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = *(short *)obj;
        v[2] = *(short *)obj;
        v[4] = e;
        v[6] = e;
        v[8] = *(short *)obj;
        v[1] = g_stage.outTop;
        v[3] = g_stage.outBottom;
        v[5] = g_stage.outBottom;
        v[7] = g_stage.outTop;
        v[9] = g_stage.outTop;
        FUN_003046e0(0xffff00, 0, v, 5, 1.0f, *(float *)(obj + 4));
    }
    return 2;
}
