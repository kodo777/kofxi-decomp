#include "symbols.h"

extern int FUN_0012e610(char *buf, int a, char *ap);
extern void FUN_0031ef60(int a, int b, char *buf);

/* FUN_0019b8c0 0x19B8C0, 176 bytes */
int FUN_0019b8c0(int a0, ...)
{
    char buf[0x78];
    int r;
    char *ap = (char *)__builtin_next_arg(a0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    int x = *(int *)((ap += 8) - 8);
    int y;
    ap += 16;
    y = *(int *)((ap += 8) - 8);
    r = FUN_0012e610(buf, y, ap);
    FUN_0031ef60(a0, x, buf);
    return r;
}
