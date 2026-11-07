/* NON-MATCHING best attempt: best 98.6%: only diff is null-path epilogue (target beqzl s0 with ld ra in delay slot returning s0; ours beqzl with daddu v0,zero,zero). Tried return 0/(int)o/shared ret var, c==21 ordering (fixed), local decl order. */
#include "symbols.h"

extern char *FUN_0018a010(int p);
extern int FUN_0013dd00(char *p);

/* FUN_0013e5e0 0x13E5E0, 192 bytes */
int FUN_0013e5e0(char *a)
{
    char *o;
    int r;
    int c;

    o = FUN_0018a010(*(int *)(a + 220));
    if (o != 0) {
        if (*(unsigned int *)(a + 568) & 0x20) {
            c = *(unsigned char *)(a + 516);
            if (c >= 160 && c < 170) {
                r = c + 80;
            } else if (c == 21) {
                r = 253;
            } else {
                r = *(unsigned char *)(o + 516);
            }
        } else {
            r = *(unsigned char *)(o + 516);
            c = FUN_0013dd00(a);
            if (c == 0 && !(*(unsigned int *)(o + 1172) & 1)) {
                *(int *)(a + 520) = 0;
                return c;
            }
        }
        return r & 0xff;
    }
    return 0;
}
