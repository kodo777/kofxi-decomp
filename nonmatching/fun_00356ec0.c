/* NON-MATCHING best attempt: best 98.7% (this file's code). Rule view: target's p==NULL beqzl -> epilogue+4 (ld ra copied, rule 2 copy: epilogue has several preds) returns p's own v0; ours goes to the shared move v0,zero block (blocked first instr -> nop). Tried 2026-12-12: return p after if(p){...} with result var / else-if / goto ret2 (93.7-97.1): p==NULL branch right, but the 0x40000 test block gets 2 preds (lui v0,4 copied, not moved) and ret2 li v0,2 not in b's slot. Early 'if (p == 0) return p;' + original body (96.0, form below): lui/ret2 both right, only remaining diff is polarity: ours bnezl v0,body; b end; ld ra vs target beqzl v0,epilogue+4. Next: early return p with polarity levers (if (p) {...} else return p ordering variants, goto to return p, !p vs p==0), opt_repositioncode on. */
#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);
extern int side_getPointActorByIndex(int i);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_00356ec0 0x356EC0, 360 bytes. best 98.7%: no default: in the switch (97.0 -> 98.7, same size now).
 * Only diff left: p==NULL target beqzl v0 -> epilogue (ld ra in delay, v0 = p's 0), ours beqz v0 -> move v0,zero; nop.
 * Worse: else { return p; } (95.6, fixes that branch but duplicates the return-2 block), if (p == 0) return 0 early (92.4).
 * int p vs char *p: no change.
 * 96.0% form (2026-12-12; every block right except the p==0 polarity: ours bnezl v0,body; b end; ld ra), case 1 tail:
 *     p = side_getPointActorByIndex(g_9e9720);
 *     if (p == 0) {
 *         return p;
 *     }
 *     *(unsigned int *)((char *)p + 0x49c) |= 0x80;
 *     array_setS16((short *)((char *)p + 652), 0, 40);
 *     if (g_1d4d918 & 0x80) {
 *         if (g_9e9720 == side_judgeMatchWinner()) { (*(short *)&g_challenge.h32) = 0x2000; return 1; }
 *         return 2;
 *     }
 *     if (g_1d4d918 & 0x40000) {
 *         return 2;
 *     }
 *     break;
 */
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
