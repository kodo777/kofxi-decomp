#include "symbols.h"

extern int *side_getPointTaskByIndex(void);

/* FUN_0018a040 0x18A040, 48 bytes */
int FUN_0018a040(void)
{
    int *p = side_getPointTaskByIndex();
    return p ? p[4] : 0;
}
