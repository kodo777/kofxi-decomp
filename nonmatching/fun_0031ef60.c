/* NON-MATCHING best attempt: best 97.0%: varargs solved with 0x19B810 recipe __builtin_args_info(2) (65.7->86.8%); int x, px computed after the vsprintf call (93.8%); int px with (unsigned short) casts on init and +16, s declared after px (97.0%, size equal). Left: x is copied to s1 (target s2, same reg as px, so x and px should share it; sq s0 ordering follows) and px+16 temp is a1 vs target a2 (swapped with g_1da2a10+1 temp). Try: reuse x itself as px (x = (unsigned short)(x*16)), or the order of the three g_1da42c0 stores/the counter increment */
#include "symbols.h"

extern int FUN_0012e610(char *buf, int fmt, char *ap);
extern short FUN_0031ea20(int c);

/* FUN_0031ef60 0x31EF60, 320 bytes */
void FUN_0031ef60(int x, unsigned short y, int fmt, ...)
{
    char buf[0x100];
    char *ap = (char *)__builtin_next_arg(fmt) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    int px;
    char *s;
    short g;

    FUN_0012e610(buf, fmt, ap);
    px = (unsigned short)(x * 16);
    s = buf;
    if (buf[0] != 0) {
        do {
            if (g_1da2a10 >= 32) {
                *(int *)1 = 1;
            }
            {
                int c2 = (unsigned short)*s++;
                if (c2 >= 97 && c2 < 123) {
                    c2 = (unsigned short)(c2 - 32);
                }
                g = FUN_0031ea20(c2);
            }
            g_1da42c0[g_1da2a10 * 3] = px;
            g_1da42c0[g_1da2a10 * 3 + 1] = y * 16;
            g_1da42c0[g_1da2a10 * 3 + 2] = g;
            g_1da2a10++;
            px = (unsigned short)(px + 16);
        } while (*s != 0);
    }
}
