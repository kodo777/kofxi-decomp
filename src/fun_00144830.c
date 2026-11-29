#include "symbols.h"

/* bullet_cmdSetEdgeBranchTop 0x144830, 112 bytes */
/* desc: Script command that arms a conditional branch taken when the object passes the top edge margin. */
int bullet_cmdSetEdgeBranchTop(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 1084) = a[0];
    *(unsigned short *)(b + 1086) = a[1];
    *(short *)(b + 1088) = (int)((float)(unsigned int)a[2] * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x1;
    return 3;
}
