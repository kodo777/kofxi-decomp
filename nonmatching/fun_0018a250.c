/* NON-MATCHING best attempt: best 80.5%: remaining diffs lui/sll scheduling at entry, slti+bnez vs bltz/bgez branch form; tried volatile count ptr (reload ok), volatile g_9bdb55, int v, if/else order */
/* this attempt keeps its own declaration of g_9bdb55 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define g_9bdb55 g_9bdb55_symbols_h
#include "symbols.h"
#undef g_9bdb55

extern volatile unsigned char g_9bdb55[]; /* 0x9BDB55 = g_sides[].b05 */

/* FUN_0018a250 0x18A250, 160 bytes */
short FUN_0018a250(unsigned char side)
{
    int off = side * 0x248;
    short sum = 0;
    int i = 0;
    if (g_9bdb55[off] > 0) {
        char *p = (char *)g_sides + off;
        volatile unsigned char *n = (unsigned char *)p + 5;
        do {
            int v = *(short *)(p + 0x154);
            if (v >= 0) {
                sum += v;
            } else {
                sum -= 1;
            }
            i++;
            p += 0x20;
        } while (i < *n);
    }
    return sum;
}
