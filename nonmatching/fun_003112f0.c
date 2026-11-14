/* NON-MATCHING best attempt: best 63.1%: target keeps float in $f20 and does cvt.w.s after fptodp/dpmul/dptoul calls; ours hoists cvt.w.s before the calls and uses s0/s1 for the int. Tried: inline (int)f, int n local, cs local, unsigned cast, variadic proto */
#include "symbols.h"
#include "challenge.h"

extern char s_403730[], s_403740[], s_403750[], s_403760[];
extern signed char g_9bd9f8;
void FUN_0019b8c0(int a, int b, double c, int d, char *e, ...);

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
            float f = (*(float *)&g_challenge.w04);
            int cs = (unsigned)(100.0 * f);
            int n;
            n = f;
            FUN_0019b8c0(16, 28, 15.5, 12, s_403740, n / 60 , n % 60, cs % 100);
        } else if ((*(volatile unsigned char *)&g_challenge.b09)) {
            FUN_0019b8c0(17, 28, 15.5, 12, s_403750, (*(int *)&g_challenge.w24), (*(volatile unsigned char *)&g_challenge.b09));
        }
    } else if ((unsigned)(m - 1) < 2) {
        FUN_0019b800(-1);
        FUN_0019b8c0(16, 28, 15.5, 12, s_403760, g_9bd9f8 + 1);
    }
}
