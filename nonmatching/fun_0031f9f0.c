/* NON-MATCHING best attempt: best 95.6%: clamp tail layout. Attempt 6 (single shared clamp 'if(d>16)d=16; else if(d<-16)d=-16; return d;' after if/else d) gives exactly the target's FIRST clamp (bnezl/slti -16 delay, b end li 16, beqzl to epilogue+4, b end li -16) but no tail duplication (77.7%). Next try: first block 'if(d>16) d=16; else if(d<-16) d=-16; return d;' (assign, not return) + second block 'return 16 / d=-16 / return d'. Also tried: return-per-branch in block1 (94.8%, beqz to separate b-epilogue block not threaded), ternary (94.8%), if(d>=-16) return d (94.3%, same size, wrong polarity) */
#include "symbols.h"
#include "camera.h"

extern int side_getMemberField10(int side, int member);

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
        d = (g_stage.h - 480) - ((672 - minY) / 4) - (*(short *)&g_cam.scrollY);
        if (d > 16) {
            return 16;
        }
        if (!(d < -16)) {
            return d;
        }
        return -16;
    }
    d = 672 - (*(short *)&g_cam.scrollY);
    if (d > 16) {
        return 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}
