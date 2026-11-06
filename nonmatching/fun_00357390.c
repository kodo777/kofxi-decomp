/* NON-MATCHING best attempt: best 89.7%: target has beqzl/b around if-then with addiu a0,c+1 and li a1,-1 hoisted into delay slot (extra 4 bytes); ours emits bnez skip and ori 0xffff. Tried local temp, empty-then/else, ++c, short/uchar temps, goto */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

/* FUN_00357390 0x357390, 144 bytes */
int FUN_00357390(void)
{
    unsigned char c = g_challenge.step;
    if (c == 0) {
        g_challenge.h3a = -1;
        g_challenge.step = c + 1;
    } else {
        goto skip;
    }
skip:
    if (g_1d4d918 & 0x80) {
        if (g_9e9720 == FUN_003114d0()) {
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
