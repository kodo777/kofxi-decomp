/* NON-MATCHING best attempt: best 99.0%: only temp regs differ at tail (v1/a0 swapped for loaded v vs scaled idx); tried base char* /int*, idx local, pointer temp, inline index, inline call as array index (69.7%), copy v to local after call, commuted idx*4+base */
#include "symbols.h"
#include "menuctx.h"

extern char *g_9eb7d0;
extern void FUN_00203a70(unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);

/* FUN_00205390 0x205390, 128 bytes */
void FUN_00205390(int a, int b)
{
    unsigned int v;
    char *base;
    int idx;
    FUN_00203a70(&v, a, b + 1);
    base = g_9eb7d0 + 0x20400;
    idx = FUN_00205130(*(unsigned char *)((char *)(a + (int)g_menuCtx) + 0x524), b + 1);
    *(unsigned int *)(idx * 4 + base) = v;
}
