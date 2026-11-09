/* NON-MATCHING best attempt: best 95.6%: clamp tail layout differs (target: d>16 -> b end; li 16, then slti -16 beqzl to epilogue); tried single return, nested if, return-per-branch, else-if variants */
#include "symbols.h"

extern int side_getMemberField10(int side, int member);
extern unsigned short g_stageH;   /* 0x92F102 */
extern short g_9bdb22;            /* 0x9BDB22 */

/* FUN_0031f9f0 0x31F9F0, 336 bytes */
int FUN_0031f9f0(void)
{
    int i, j;
    short minY = 672;
    int d;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            char *p = (char *)side_getMemberField10(i, j);
            if (p != 0 && !(*(unsigned char *)(p + 0x8c) & 4) && !(*(int *)(p + 0x494) & 1)) {
                short y = *(short *)(p + 2);
                if (y < minY) {
                    minY = y;
                }
            }
        }
    }
    if (minY < 672) {
        d = (g_stageH - 480) - ((672 - minY) / 4) - g_9bdb22;
        if (d > 16) {
            return 16;
        } else if (d < -16) {
            d = -16;
        }
        return d;
    }
    d = 672 - g_9bdb22;
    if (d > 16) {
        return 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}
