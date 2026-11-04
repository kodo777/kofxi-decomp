#include "symbols.h"

extern void FUN_00203a70(unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205180 0x205180, 144 bytes */
void FUN_00205180(int a)
{
    unsigned int v;
    char *base = g_9eb7d0 + 0x20400;
    int i;
    for (i = 1; i < 16; i++) {
        FUN_00203a70(&v, a, i);
        *(unsigned int *)(base + FUN_00205130(a, i) * 4) = v;
    }
}
