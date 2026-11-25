/* NON-MATCHING best attempt: best 70.7%: optsweep pragma no_branch_likely is WRONG here (target uses beql at the m==3 return and bnel; pragma gives beq+nop, 63.1%). Without it, cvt.w.s(trunc) of g_challenge.w04 float is always placed right after lwc1, before fptodp/dpmul/dptoul, with n kept in s0; target keeps float in f20 across the calls and truncs after (100.0 in s0). Codegen byte-identical for all of: cs passed as param of a nested inline (drawTime2(t, (unsigned)(100.0*t))), reading the global twice with no float local, all conversions inside the call args. Ours 472 vs target 476 bytes. Untried: float t passed through a real (non-inline) arg / different -O for this fn, t as double local, a loop/if around n. */
#include "symbols.h"
#include "challenge.h"

extern char s_403730[], s_403740[], s_403750[], s_403760[];
extern signed char g_9bd9f8;
void FUN_0019b8c0(int a, int b, double c, int d, char *e, ...);

static inline void drawTime(void)
{
    float t = (*(float *)&g_challenge.w04);
    FUN_0019b8c0(16, 28, 15.5, 12, s_403740, (int)t / 60, (int)t % 60, (int)(unsigned int)(100.0 * t) % 100);
}

/* FUN_003112f0 0x3112F0, 480 bytes */
void FUN_003112f0(void)
{
    int m = g_9bdb10 & 3;
    if (m == 3) return;
    if (g_gameMode == 13) {
        FUN_0019b800(-1);
        FUN_0019b8c0(15, 28, 15.5, 12, s_403730, FUN_00342e50() + 1);
    } else if (g_gameMode == 6 || g_gameMode == 14) {
    } else if (g_gameMode == 7) {
        FUN_0019b800(-1);
        if ((*(volatile unsigned char *)&g_challenge.b08)) {
            drawTime();
        } else if (g_challenge.b09) {
            FUN_0019b8c0(17, 28, 15.5, 12, s_403750, (*(int *)&g_challenge.w24), g_challenge.b09);
        }
    } else if ((unsigned)(m - 1) < 2) {
        FUN_0019b800(-1);
        FUN_0019b8c0(16, 28, 15.5, 12, s_403760, g_9bd9f8 + 1);
    }
}
