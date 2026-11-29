#include "symbols.h"
extern int FUN_0012e610(char *buf, int a, char *ap);
extern void gfx_queuePrintf(int a, int b, char *buf);

/* FUN_0019b810 0x19B810, 176 bytes */
int FUN_0019b810(int a0, ...)
{
    char buf[0x78];
    int r;
    char *ap = (char *)__builtin_next_arg(a0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    int x = *(int *)((ap += 8) - 8);
    int y = *(int *)((ap += 8) - 8);
    r = FUN_0012e610(buf, y, ap);
    gfx_queuePrintf(a0, x, buf);
    return r;
}
