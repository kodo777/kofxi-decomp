#include "symbols.h"

extern int bullet_callScriptFunc(void *a0, int idx);

/* bullet_cmdCallFuncIfFlag2 0x144350, 64 bytes */
/* desc: Script command that calls a script table function only when the object's flag 2 is set. */
int bullet_cmdCallFuncIfFlag2(unsigned short *a0, unsigned char *a1)
{
    if (a1[1080] & 2) {
        bullet_callScriptFunc(a1, *a0);
    }
    return 1;
}
