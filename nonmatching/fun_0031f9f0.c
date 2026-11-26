/* NON-MATCHING best attempt: best 95.6%: clamp tail layout. Original form leaves a dead slti (bnezl delay copy not removed) and an unfilled 'li -16; b end; nop' in both clamps (target removes the dead slti, threads li -16 into the b slot): 12 bytes extra. Parked phase 2 tried: goto clamp from block1 into block2's 'd=-16' (94.3%, SAME SIZE 324 as target; only diff block1 uses v1 not at for slti -16 and bnezl->clamp instead of beqzl->end+4 then b clamp; inverting to 'if(d>=-16) return d; goto clamp;' compiles identically); shared 'return -16' after if/else with 'if(d>=-16) return d' in both (94.4%, v1 everywhere); opt_repositioncode on (worse); block1 'd=16' assign (95.5%). Next: goto form with something that keeps the slti in at (compare in condition), e.g. block1 'if(d<=16){if(d<-16)goto clamp;return d;}return 16;' */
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
        } else if (d < -16) {
            d = -16;
        }
        return d;
    }
    d = 672 - (*(short *)&g_cam.scrollY);
    if (d > 16) {
        return 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}
