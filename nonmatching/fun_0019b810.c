/* NON-MATCHING best attempt: best 65.7%: varargs fn (1 named arg); frame size now matches (buf[0x78]) but CW folds n=1 so the li v1,1/slti runtime va_start test is missing; __builtin_args_info(0) ICEs CodeGen.c 897; same blocker as FUN_0015c870 */
#include "symbols.h"

extern int FUN_0012e610(char *buf, int a, char *ap);
extern void FUN_0031ef60(int a, int b, char *buf);

/* FUN_0019b810 0x19B810, 176 bytes */
int FUN_0019b810(int a0, ...)
{
    char buf[0x78];
    int n = 1;
    char *ap = (char *)__builtin_next_arg(a0) - (n >= 8 ? 0 : (8 - n) * 8);
    int x = *(int *)ap;
    int r = FUN_0012e610(buf, *(int *)(ap + 8), ap + 16);
    FUN_0031ef60(a0, x, buf);
    return r;
}
