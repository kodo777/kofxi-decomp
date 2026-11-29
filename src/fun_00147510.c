#include "symbols.h"

extern int bullet_callScriptFunc(void *a0, int idx);

/* bullet_cmdCallFunc_2 0x147510, 48 bytes */
/* desc: identical body to bullet_cmdCallFunc; calls the indexed script function. */
int bullet_cmdCallFunc_2(unsigned short *a0, void *a1)
{
    bullet_callScriptFunc(a1, *a0);
    return 1;
}
