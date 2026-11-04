/* NON-MATCHING best attempt: best 89.6%: target keeps call result in a0 (ec in a1, p a2, i a3) across loop; ours puts ec in a0, p a1, i a2 and copies r to a0 at call. Tried hoisted ec, decl order, do-while, copy var q */
#include "symbols.h"

extern char *FUN_0018a010(int);
extern int FUN_00171ab0(int);
extern int FUN_0016a220(int a, int b, int c, int d);

/* FUN_0016a6b0 0x16A6B0, 160 bytes */
int FUN_0016a6b0(char *obj)
{
    char *s0 = FUN_0018a010(*(int *)(obj + 0xdc));
    int r;
    unsigned short ec;
    char *p;
    int i;
    if (s0 == 0) {
        return 0;
    }
    r = FUN_00171ab0(*(int *)(obj + 0xdc));
    ec = *(unsigned short *)(s0 + 0xec);
    for (i = 0, p = s0; i < 2; i++, p += 0x1c) {
        if (*(unsigned short *)(p + 0x3ba) == ec) {
            return FUN_0016a220(r, 4, *(unsigned short *)(s0 + i * 0x1c + 0x3c6), 1);
        }
    }
    return r;
}
