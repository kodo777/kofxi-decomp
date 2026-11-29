#include "symbols.h"

/* bullet_cmdSetEdgeBranchBottom 0x144590, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the object passes the bottom edge margin. */
int bullet_cmdSetEdgeBranchBottom(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1090) = a[0];
    *(unsigned short *)(b + 1092) = a[1];
    v = a[2];
    *(short *)(b + 1094) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 2;
    return 3;
}
