/* NON-MATCHING best attempt: best 95.7%: switch fixed by if (o0 != 2) switch {case 0; case 1} (92.9->95.7). Remaining is one cause: target keeps every beql dead copy (li v1,1 in ternary, move a0,zero / li a0,1 in case 1) and does not thread b->b (loop exit b 33af40 -> b end, lone nop after loop; if (g_9bd590) return as beqz/nop/b end). Ours drops all of them. Tried with no change: ternary vs per-arm, return vs break in loop, empty-then else-if for g_9bd590, #pragma opt_unroll_loops off. Also lb vs lbu of g_sides member index (needs signed char member) and addu a0,a0,a1 operand order at the end. Next: other optimizer pragmas / a different file-level setting */
#include "symbols.h"
#include "challenge.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_003054d0(void);
extern void FUN_0033b1a0(int);
extern unsigned char g_9e9730;
extern char g_9cb290[];
extern short g_9e8af2;
extern int g_9e8af4;

/* FUN_0033ae30 0x33AE30, 880 bytes */
void FUN_0033ae30(void)
{
    if (g_gameMode != 13 && g_9e9738 == 0 && g_9bd9d0 != 255 && (g_1d4d918 & 4) && !(g_1d4d918 & 0x20180)) {
        if (g_gameMode != 8) {
            if (g_gameMode != 7 || g_challenge.b0b == 0) {
                int i;
                for (i = 0; i < 2; i = (signed char)(i + 1)) {
                    signed char c = i;
                    if ((g_9bdb10 & (1 << c)) && FUN_001a3420(c, 0, 1)) {
                        g_9e95c0 = i != 0 ? 2 : 1;
                        FUN_003054d0();
                        return;
                    }
                }
            }
        } else if (g_gameMode == 8) {
            if (g_practice.o0 != 2) switch (g_practice.o0) {
            case 0:
                if (FUN_001a3420(g_9e9748, 0, 1)) {
                    FUN_0033b1a0(g_9e9748);
                }
                break;
            case 1:
                if (FUN_001a3420(0, 0, 1)) {
                    if (g_9e95c0 == 9) {
                        if (g_9e9730 == 0) {
                            FUN_0033b1a0(0);
                        }
                    } else {
                        FUN_0033b1a0(0);
                    }
                }
                if (FUN_001a3420(1, 0, 1)) {
                    if (g_9e95c0 == 9) {
                        if (g_9e9730 == 1) {
                            FUN_0033b1a0(1);
                        }
                    } else {
                        FUN_0033b1a0(1);
                    }
                }
                break;
            }
            if (g_9e95c0 != 9 && g_practice.o0 == 0 && g_practice.o2 == 7 && g_9e9738 == 0) {
                if (g_9bd590 != 0) {
                    return;
                }
                if (!(g_9bda70 & 0x7F)) {
                    signed char t = g_9e9748 ^ 1;
                    unsigned char *e = (unsigned char *)&g_9e8af0 + t * 12;
                    if (*e == 0) {
                        *e = 3;
                        *(short *)((char *)&g_9e8af2 + t * 12) = 0;
                        *(int *)((char *)&g_9e8af4 + t * 12) =(signed char)g_sides[t].member[g_sides[t].b03].m01 * 0x4B2
                                          + (int)(g_9cb290 + t * 0xE612);
                    }
                }
            }
        }
    }
}
