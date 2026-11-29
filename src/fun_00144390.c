#include "symbols.h"

extern int bullet_callScriptFunc(int a0, int idx);

/* bullet_cmdCallFunc 0x144390, 48 bytes */
/* desc: Script command that calls a script table function unconditionally. */
int bullet_cmdCallFunc(unsigned short *a, int b)
{
    bullet_callScriptFunc(b, *a);
    return 1;
}
