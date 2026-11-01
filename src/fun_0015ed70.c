#include "symbols.h"

void FUN_0015ed20(char *p);

/* FUN_0015ed70 0x15ED70, 32 bytes */
void FUN_0015ed70(char *p)
{
    *(int *)p = 0;
    *(int *)(p + 4) = 0;
    *(int *)(p + 8) = 0;
    *(short *)(p + 12) = 0;
    *(char *)(p + 34) = 0;
    *(unsigned short *)(p + 32) = 0xffff;
    FUN_0015ed20(p);
}
