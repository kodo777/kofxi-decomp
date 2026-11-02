#include "symbols.h"

extern void FUN_0015eff0(void *p, int v);
extern void FUN_0015f340(void *p, int v);
extern int FUN_0018d7c0(unsigned short a);

/* fun_0015ef80 0x15EF80, 112 bytes */
int FUN_0015ef80(char *p, int a1)
{
    char *q = p + 0x268;
    if (*(int *)(p + 0x270) & 8) {
        FUN_0015eff0(q, FUN_0018d7c0(*(unsigned short *)(p + 0xea)));
    }
    FUN_0015f340(p, a1);
    return 0;
}
