#include "symbols.h"

extern int bullet_callScriptFunc(void *a0, int idx);

/* bullet_cmdCallFuncIfFlag2_2 0x1474D0, 64 bytes */
/* desc: identical body to bullet_cmdCallFuncIfFlag2; calls the indexed script function when the first-frame flag is set. */
int bullet_cmdCallFuncIfFlag2_2(unsigned short *a, unsigned char *b)
{
    if (b[1080] & 2) {
        bullet_callScriptFunc(b, *a);
    }
    return 1;
}
