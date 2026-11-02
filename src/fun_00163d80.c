#include "symbols.h"

/* FUN_00163d80 0x163D80, 96 bytes */
void FUN_00163d80(void *p)
{
    int *q = (int *)p;
    if (*q != 0) {
        FUN_001b04a0(*q);
        *q = 0;
    }
    g_9b4798 = 0;
    g_9b47a0 = 0;
    g_9b47b0 = 0;
    g_9b47a8 = 0;
    g_9b47d0 = 0;
}
