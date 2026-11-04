/* NON-MATCHING best attempt: best 94.6%: same as sibling 0x307630; scheduler puts addiu %lo(g_1d4d970) before lui 0x1000/lui hi(g_1d4d948) (target after). Tried temp v, local base ptr b, reordering load before sq (55%) */
#include "symbols.h"
extern void FUN_0010cee0(int, void *);
extern void FUN_00311e90(void);

/* FUN_00311eb0 0x311EB0, 160 bytes */
void FUN_00311eb0(void)
{
    int *p;
    int off;
    char *b = g_1d4d970;
    g_1d4d960 = 0;
    off = g_1d4d948 * 12;
    *(int *)&g_1d4d960 = off + 0x10000000;
    p = (int *)(b + off * 16);
    *(__int128 *)p = 0;
    *p = 0x70000000;
    FUN_0010cee0(0, p);
    FUN_00102810(g_9be688, &g_1d4d960);
    while (*(volatile int *)0x1000A000 & 0x100) {}
    FUN_00311e90();
}
