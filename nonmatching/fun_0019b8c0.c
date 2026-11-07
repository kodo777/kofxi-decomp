/* NON-MATCHING best attempt: best 65.0%: varargs fn (1 named arg), same blocker as FUN_0019b810/FUN_0015c870: CW folds n=1 so li v1,1/slti runtime test missing; volatile n tried (40.4%, worse: stores n to stack) */
#include "symbols.h"

extern int FUN_0012e610(char *buf, int a, char *ap);
extern void FUN_0031ef60(int a, int b, char *buf);

/* FUN_0019b8c0 0x19B8C0, 176 bytes */
int FUN_0019b8c0(int a0, ...)
{
    char buf[0x78];
    int n = 1; /* volatile int n gave 40.4% */
    char *ap = (char *)__builtin_next_arg(a0) - (n >= 8 ? 0 : (8 - n) * 8);
    int x = *(int *)ap;
    int r = FUN_0012e610(buf, *(int *)(ap + 24), ap + 32);
    FUN_0031ef60(a0, x, buf);
    return r;
}
