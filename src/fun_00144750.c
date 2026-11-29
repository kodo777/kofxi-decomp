#include "symbols.h"

/* bullet_cmdSetEdgeBranchBack 0x144750, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the object passes the back edge margin. */
int bullet_cmdSetEdgeBranchBack(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1096) = a[0];
    *(unsigned short *)(b + 1098) = a[1];
    v = a[2];
    *(short *)(b + 1100) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x4;
    return 3;
}
