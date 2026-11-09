/* NON-MATCHING best attempt: best 65.7%: varargs fn (3 named args), same blocker as FUN_0019b810/FUN_0015c870: CW folds n=3 so li v1,3/slti runtime va_start test missing; __builtin_va_start is not a builtin (syntax error) */
#include "symbols.h"

extern int FUN_0012e610(char *buf, int fmt, char *ap);
extern short FUN_0031ea20(int c);

/* FUN_0031ef60 0x31EF60, 320 bytes */
void FUN_0031ef60(unsigned short x, unsigned short y, int fmt, ...)
{
    char buf[0x100];
    char *s;
    int n = 3;
    char *ap = (char *)__builtin_next_arg(fmt) - (n >= 8 ? 0 : (8 - n) * 8);
    unsigned short px = x * 16;
    short g;

    FUN_0012e610(buf, fmt, ap);
    s = buf;
    if (buf[0] != 0) {
        do {
            if (g_1da2a10 >= 32) {
                *(int *)1 = 1;
            }
            {
                int c = *s++;
                unsigned short c2 = c;
                if (c2 >= 97 && c2 < 123) {
                    c2 = c2 - 32;
                }
                g = FUN_0031ea20(c2);
            }
            g_1da42c0[g_1da2a10 * 3] = px;
            g_1da42c0[g_1da2a10 * 3 + 1] = y * 16;
            g_1da42c0[g_1da2a10 * 3 + 2] = g;
            g_1da2a10++;
            px = px + 16;
        } while (*s != 0);
    }
}
