/* NON-MATCHING best attempt: best 99.6%: only the lhu temp register differs (ours a0, target t1); tried while/for/continue, int/ushort/unsigned temp local, const local for 128, for(;;) with break */
#include "symbols.h"

/* FUN_0020dee0 0x20DEE0, 160 bytes */
void FUN_0020dee0(int a, int b, unsigned short *p, int n)
{
    while (*p != 0xffff && n > 0) {
        if (*p != 0xfffe) {
            FUN_0020dcf0(a, b, 128, 128, 128);
        }
        a += 16;
        p++;
        n--;
    }
}
