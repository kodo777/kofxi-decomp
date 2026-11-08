/* NON-MATCHING best attempt: best 99.2%: loaded u16 temp in a0 vs target t1 (only diff); tried while/for/do-while, local v, register, int consts, variadic proto */
/* this attempt keeps its own declaration of FUN_0020dcf0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0020dcf0 FUN_0020dcf0_symbols_h
#include "symbols.h"
#undef FUN_0020dcf0
extern void FUN_0020dcf0(int, int, int, int, int);

/* FUN_0020dda0 0x20DDA0, 128 bytes */
void FUN_0020dda0(int a, int b, unsigned short *p)
{
    register unsigned short v = *p;

    if (v != 0xffff) {
        do {
            if (v != 0xfffe) {
                FUN_0020dcf0(a, b, 128, 128, 128);
            }
            p += 1;
            v = *p;
            a += 16;
        } while (v != 0xffff);
    }
}
