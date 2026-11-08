/* NON-MATCHING best attempt: best 99.6%: only the lhu temp register differs (ours a0, target t1); tried while/for/continue, int/ushort/unsigned temp local, const local for 128, for(;;) with break */
/* this attempt keeps its own declaration of FUN_0020dcf0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0020dcf0 FUN_0020dcf0_symbols_h
#include "symbols.h"
#undef FUN_0020dcf0
extern void FUN_0020dcf0(int, int, int, int, int);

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
