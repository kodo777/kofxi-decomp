#include "symbols.h"

extern void FUN_001b04a0(int p);
extern void file_resetLoadStatus(void);
extern int g_9bd3a0;
extern int g_9bd3b0[32];

/* slots32_release 0x197F80, 112 bytes */
void slots32_release(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (g_9bd3b0[i] != 0) {
            FUN_001b04a0(g_9bd3b0[i]);
            g_9bd3b0[i] = 0;
        }
    }
    file_resetLoadStatus();
    g_9bd3a0 = 0;
}
