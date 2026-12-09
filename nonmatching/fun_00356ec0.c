/* NON-MATCHING best attempt: best 98.7%: removing default: from the switch fixed the layout (97.0->98.7, size equal); int p / extern int side_getPointActorByIndex neutral. Only diff: p==NULL target beqzl v0,epilogue+4 with ld ra in delay (returns p's own 0) vs ours beqz v0 -> move v0,zero; nop. else{return p;} fixes that branch but duplicates the return-2 block (95.6); early if(p==0) return 0 (92.4). Next: pragmas (no_branch_likely off/opt_propagation) on the no-default form, return-variable shapes, permuter (register-free diff) */
#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);
extern int side_getPointActorByIndex(int i);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_00356ec0 0x356EC0, 360 bytes. best 98.7%: no default: in the switch (97.0 -> 98.7, same size now).
 * Only diff left: p==NULL target beqzl v0 -> epilogue (ld ra in delay, v0 = p's 0), ours beqz v0 -> move v0,zero; nop.
 * Worse: else { return p; } (95.6, fixes that branch but duplicates the return-2 block), if (p == 0) return 0 early (92.4).
 * int p vs char *p: no change. Untried: no_branch_likely/opt_* pragmas on this no-default form, return-variable forms. */
int FUN_00356ec0(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.w18 = 6;
        g_challenge.flags |= 0x80;
        g_challenge.flags |= 0x20000;
        g_challenge.flags |= 0x02000000;
        g_challenge.step = s + 1;
        break;
    case 1: {
        int p;
        g_sides[g_9e9720].i38 = 560;
        g_sides[g_9e9720].i3c = 224;
        g_sides[g_9e9720 ^ 1].i38 = 560;
        g_sides[g_9e9720 ^ 1].i3c = 224;
        p = side_getPointActorByIndex(g_9e9720);
        if (p != 0) {
            *(unsigned int *)((char *)p + 0x49c) |= 0x80;
            array_setS16((short *)((char *)p + 652), 0, 40);
            if (g_1d4d918 & 0x80) {
                if (g_9e9720 == side_judgeMatchWinner()) {
                    (*(short *)&g_challenge.h32) = 0x2000;
                    return 1;
                }
                return 2;
            }
            if (g_1d4d918 & 0x40000) {
                return 2;
            }
        }
        break;
    }
    }
    return 0;
}
