#include "symbols.h"

extern int bullet_callScriptFunc(void *a0, int idx);

/* FUN_00147510 0x147510, 48 bytes */
int FUN_00147510(unsigned short *a0, void *a1)
{
    bullet_callScriptFunc(a1, *a0);
    return 1;
}
