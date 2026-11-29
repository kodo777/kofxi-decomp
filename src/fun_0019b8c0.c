#include "symbols.h"
extern int FUN_0012e610(char *buf, int a, char *ap);
extern void gfx_queuePrintf(int a, int b, char *buf);

/* gfx_drawStringf 0x19B8C0, 176 bytes */
/* desc: Formats a printf-style string into a buffer and draws it at the given position. */
int gfx_drawStringf(int a0, ...)
{
    char buf[0x78];
    int r;
    char *ap = (char *)__builtin_next_arg(a0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    int x = *(int *)((ap += 8) - 8);
    int y;
    ap += 16;
    y = *(int *)((ap += 8) - 8);
    r = FUN_0012e610(buf, y, ap);
    gfx_queuePrintf(a0, x, buf);
    return r;
}
