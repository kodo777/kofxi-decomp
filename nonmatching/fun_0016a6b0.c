/* NON-MATCHING best attempt: best 91.0%: break form (r = FUN_0016a220(r,...); break; return r) fixes branch/epilogue layout (89.6->91.0); left: target keeps r in a0 from the call (move a0,v0 before loop), ec a1, p a2, i a3; ours ec a0, i a2, p a1 and copies r at call; index addu operand order v0,s0 differs even with i*0x1c+s0. Tried struct array view (88.2), scoped copy var + do-while (89.7). Register-only now: permuter candidate */
#include "symbols.h"

extern char *FUN_0018a010(int);
extern int FUN_00171ab0(int);
extern int FUN_0016a220(int a, int b, int c, int d);

/* FUN_0016a6b0 0x16A6B0, 160 bytes */
int FUN_0016a6b0(char *obj)
{
    char *s0 = FUN_0018a010(*(int *)(obj + 0xdc));
    int r;
    int i;
    char *p;
    if (s0 == 0) {
        return 0;
    }
    r = FUN_00171ab0(*(int *)(obj + 0xdc));
    for (i = 0, p = s0; i < 2; i++, p += 0x1c) {
        if (*(unsigned short *)(p + 0x3ba) == *(unsigned short *)(s0 + 0xec)) {
            r = FUN_0016a220(r, 4, *(unsigned short *)(i * 0x1c + s0 + 0x3c6), 1);
            break;
        }
    }
    return r;
}
