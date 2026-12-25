/* NON-MATCHING best attempt: best 95.8% (2026-12-25: the g_sides member index b03 is signed, lb as in the original; mipsdiff found the lbu): now with #pragma opt_propagation off + opt_unroll_loops off and a do-while loop (lb of g_sides member index fixed; prop off alone 94.4% with a loop pre-test). Remaining: target keeps the unreachable original of each beql-filled delay slot (li v1,1 after the ternary, move a0,zero x2 and li a0,1 in case 1) plus two lone nops (loop exit, g_9bd590 return), and addu a0,a0,a1 order (swapping source operands: no change). Tried this round: no_branch_likely on (optsweep hint, 91.0%, it removes the beql the target has), opt_dead_code off (no effect), peephole off (far worse). The kept dead copies look like a missing back-end cleanup, not source shape. Next: other back-end pragmas (opt_repositioncode, schedule variants) or permuter on addu order */
#include "symbols.h"
#include "challenge.h"

extern int pad_readButtons(int, int, int);
extern void pause_open(void);
extern void practice_handleSelectButton(int);
extern unsigned char g_9e9730;
extern char g_9cb290[];
extern short g_9e8af2;
extern int g_9e8af4;

/* FUN_0033ae30 0x33AE30, 880 bytes
 * best 95.7% (2026-11-26): opt_propagation off fixes lb (signed member index); with it the loop needs do-while
 * and opt_unroll_loops off to lose the pre-test. opt_dead_code off: no effect. no_branch_likely on: 91.0%, peephole off: far worse.
 * Left: target keeps the unreachable original of every beql-filled delay slot (li v1,1 after ternary, move a0,zero x2,
 * li a0,1 in case 1), two lone nops (after loop exit, before b end for g_9bd590), addu a0,a0,a1 operand order (source swap: no change). */
#pragma push
#pragma opt_propagation off
#pragma opt_unroll_loops off
#pragma opt_dead_code off
void FUN_0033ae30(void)
{
    if (g_gameMode != 13 && g_9e9738 == 0 && g_9bd9d0 != 255 && (g_1d4d918 & 4) && !(g_1d4d918 & 0x20180)) {
        if (g_gameMode != 8) {
            if (g_gameMode != 7 || g_challenge.b0b == 0) {
                int i;
                i = 0;
                do {
                    signed char c = i;
                    if ((g_9bdb10 & (1 << c)) && pad_readButtons(c, 0, 1)) {
                        g_9e95c0 = i != 0 ? 2 : 1;
                        pause_open();
                        return;
                    }
                    i = (signed char)(i + 1);
                } while (i < 2);
            }
        } else if (g_gameMode == 8) {
            if (g_practice.o0 != 2) switch (g_practice.o0) {
            case 0:
                if (pad_readButtons(g_9e9748, 0, 1)) {
                    practice_handleSelectButton(g_9e9748);
                }
                break;
            case 1:
                if (pad_readButtons(0, 0, 1)) {
                    if (g_9e95c0 == 9) {
                        if (g_9e9730 == 0) {
                            practice_handleSelectButton(0);
                        }
                    } else {
                        practice_handleSelectButton(0);
                    }
                }
                if (pad_readButtons(1, 0, 1)) {
                    if (g_9e95c0 == 9) {
                        if (g_9e9730 == 1) {
                            practice_handleSelectButton(1);
                        }
                    } else {
                        practice_handleSelectButton(1);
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
                        *(int *)((char *)&g_9e8af4 + t * 12) = (int)(g_9cb290 + t * 0xE612)
                                          + (signed char)g_sides[t].member[(signed char)g_sides[t].b03].m01 * 0x4B2;
                    }
                }
            }
        }
    }
}
#pragma pop
