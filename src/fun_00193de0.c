#include "symbols.h"

extern unsigned char *side_getMemberActor(int a);

/* FUN_00193de0 0x193DE0, 160 bytes */
int FUN_00193de0(Actor *a)
{
    int n;
    if (!(side_getMemberActor(a->id)[0x4f0] & 0x80) && !(a->h3a4 & 0x80) && (unsigned short)g_9bd198 < 64) {
        n = (unsigned short)g_9bd198;
        g_9bd1a0[n * 2] = (int)((int *)a);
        g_9bd1a4[n * 2] = a->id;
        g_9bd198 = n + 1;
        return 0;
    }
    return -1;
}
