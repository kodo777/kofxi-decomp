#include "symbols.h"


/* FUN_001649d0 0x1649D0, 80 bytes */
void FUN_001649d0(char *arg0)
{
    char *p = *(char **)(arg0 + 0x10);
    unsigned int idx = (*(unsigned int *)(p + 0xdc) & 0xc) >> 2;
    g_sides[idx].wc0[*(unsigned char *)(p + 0x5e4)] = 0;
    FUN_00155ca0(arg0);
}
