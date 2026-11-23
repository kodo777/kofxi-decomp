/* NON-MATCHING best attempt: best 70.7%: b09 branch fixed by non-volatile g_challenge.b09 (reuses test load, andi 0xff); static inline drawTime(float) helper gave +; remaining: cvt.w.s of the float still hoisted before fptodp/dpmul/dptoul (target keeps float in $f20 across calls, 100.0 const in s0). Tried: inline (int)f in args, call-conversion as last arg, int n/cs locals, unsigned cast, variadic proto, inline helper */
#include "symbols.h"
#include "challenge.h"

extern char s_403730[], s_403740[], s_403750[], s_403760[];
extern signed char g_9bd9f8;
void FUN_0019b8c0(int a, int b, double c, int d, char *e, ...);

static inline void drawTime(float t)
{
    int cs = (unsigned int)(100.0 * t);
    int n = t;
    FUN_0019b8c0(16, 28, 15.5, 12, s_403740, n / 60, n % 60, cs % 100);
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
            drawTime((*(float *)&g_challenge.w04));
        } else if (g_challenge.b09) {
            FUN_0019b8c0(17, 28, 15.5, 12, s_403750, (*(int *)&g_challenge.w24), g_challenge.b09);
        }
    } else if ((unsigned)(m - 1) < 2) {
        FUN_0019b800(-1);
        FUN_0019b8c0(16, 28, 15.5, 12, s_403760, g_9bd9f8 + 1);
    }
}
