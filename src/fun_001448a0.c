#include "symbols.h"

/* bullet_cmdSetActorEdgeBranchTop 0x1448A0, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the linked actor passes the top edge margin. */
int bullet_cmdSetActorEdgeBranchTop(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 1108) = a[0];
    *(unsigned short *)(b + 1110) = a[1];
    *(short *)(b + 1112) = (int)((float)(unsigned int)a[2] * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x10;
    return 3;
}
