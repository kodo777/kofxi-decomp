#include "symbols.h"

/* bullet_cmdSetEdgeBranchFront 0x144670, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the object passes the front edge margin. */
int bullet_cmdSetEdgeBranchFront(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1102) = a[0];
    *(unsigned short *)(b + 1104) = a[1];
    v = a[2];
    *(short *)(b + 1106) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x8;
    return 3;
}
