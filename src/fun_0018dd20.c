#include "symbols.h"

extern char *FUN_0018dc60(void);

/* FUN_0018dd20 0x18DD20, 64 bytes */
int FUN_0018dd20(int idx)
{
    char *base = FUN_0018dc60();
    return base ? (int)base + *(unsigned short *)(base + (idx & 0xFF) * 2) : 0;
}
