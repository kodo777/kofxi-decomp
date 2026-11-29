#include "symbols.h"

extern int bullet_callScriptFunc(void *a0, int idx);

/* FUN_001474d0 0x1474D0, 64 bytes */
int FUN_001474d0(unsigned short *a, unsigned char *b)
{
    if (b[1080] & 2) {
        bullet_callScriptFunc(b, *a);
    }
    return 1;
}
