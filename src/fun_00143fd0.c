#include "symbols.h"

/* bullet_cmdResetFrameCount 0x143FD0, 16 bytes */
/* desc: Script command that clears the script frame counter at +0x400. */
int bullet_cmdResetFrameCount(void *a0, short *a1)
{
    a1[512] = 0;
    return 0;
}
