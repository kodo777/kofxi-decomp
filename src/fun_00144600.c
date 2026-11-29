#include "symbols.h"

/* bullet_cmdSetActorEdgeBranchBottom 0x144600, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the linked actor passes the bottom edge margin. */
int bullet_cmdSetActorEdgeBranchBottom(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1114) = a[0];
    *(unsigned short *)(b + 1116) = a[1];
    v = a[2];
    *(short *)(b + 1118) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x20;
    return 3;
}
