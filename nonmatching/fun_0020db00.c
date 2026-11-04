/* NON-MATCHING best attempt: best 99.2%: loop temp for the u16 load lands in a0 (r4) instead of t1 (r9), 5th arg reg naming differs; tried while/for/do-while, int vs ushort temp, K&R callee decl, const local k=128 (worse) */
#include "symbols.h"

extern void FUN_0020da70(int a, int b, int c, int d, int e);

/* FUN_0020db00 0x20DB00, 128 bytes */
void FUN_0020db00(int a, int b, unsigned short *p)
{
    while (*p != 0xffff) {
        if (*p != 0xfffe) {
            FUN_0020da70(a, b, 128, 128, 128);
        }
        p++;
        a += 32;
    }
}
