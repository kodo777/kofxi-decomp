#include "symbols.h"

/* bullet_cmdSetActorEdgeBranchFront 0x1446e0, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the linked actor passes the front edge margin. */
int bullet_cmdSetActorEdgeBranchFront(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1126) = a[0];
    *(unsigned short *)(b + 1128) = a[1];
    v = a[2];
    *(short *)(b + 1130) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x80;
    return 3;
}
