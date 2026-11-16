/* NON-MATCHING best attempt: best 97.0%: only the prologue float-setup scheduling differs (target loads scrollX/scrollY/g_92efd8/g_92efda up front, then both subs before the 45/448 mul; ours interleaves x then y). Tried: single-expression, dx/dy temps, short sx/sy temps (94.6%), volatile g_3c06e4 + if(b==0)/else-if order (fixed tails), sp60[4] declared before sp20[16] (frame ok) */
#include "symbols.h"
#include "camera.h"

typedef struct Cam30b260 { char pad[0xa0]; float rx, ry, rz; int pad2; int b0; } Cam30b260;

void FUN_0030b260(void) {
    float sp60[4];
    float sp20[16];
    float f0, f1, dx, dy;
    FUN_00104320(g_1d31f80, 568.66f, 1.0f, 1.0f, 2048.0f, 2048.0f, -2000.0f, 268435456.0f, 0.0001f, 10000.0f);
    dx = (float)(g_cam.scrollX - 0x1C0) - (float)g_92efd8;
    dy = (float)(g_cam.scrollY.v - 0xE0) - (float)g_92efda;
    f0 = (45.0f * dx) / 448.0f;
    g_3c06e0 = f0;
    g_3c06f0 = f0;
    f1 = -(3.5f * dy) / 55.0f;
    g_3c06e4 = f1;
    g_3c06f4 = f1;
    g_3c06e4 = f1 + 14.5f;
    if (g_1d34778 != 0) {
        FUN_00104148(g_1d31fc0, &g_3c06f0, g_3c0700, g_3c06d0);
        FUN_00103cc0(sp20);
        FUN_0030b940((char *)sp60,(char *)g_1d34778 + 0x20);
        FUN_001039e0(-1.0f, sp60, sp60);
        FUN_00103a48(sp20, sp20, sp60);
        FUN_00103d90(-((Cam30b260 *)g_1d34778)->rz, sp20, sp20);
        FUN_00103f78(-((Cam30b260 *)g_1d34778)->ry, sp20, sp20);
        FUN_00103e80(-((Cam30b260 *)g_1d34778)->rx, sp20, sp20);
        FUN_00103418(g_1d31fc0, g_1d31fc0, sp20);
    } else {
        FUN_00104148(g_1d31fc0, &g_3c06e0, g_3c0700, g_3c06d0);
    }
    if (g_9cb280 != 0) {
        FUN_00103418(g_1d31fc0, g_1d31fc0, g_1d31e70);
    }
    FUN_00103418(g_1d32080, g_1d31f80, g_1d31fc0);
    FUN_00103cc0(g_1d31ec0);
    if (g_1d34778 != 0) {
        FUN_00103e80(((Cam30b260 *)g_1d34778)->rx, g_1d31ec0, g_1d31ec0);
        FUN_00103f78(((Cam30b260 *)g_1d34778)->ry, g_1d31ec0, g_1d31ec0);
        FUN_00103d90(((Cam30b260 *)g_1d34778)->rz, g_1d31ec0, g_1d31ec0);
    }
    if (g_1d34770 != 0) {
        FUN_00104148(g_1d31fc0, &g_3c06f0, g_3c0700, g_3c06d0);
        FUN_00103cc0(sp20);
        FUN_0030b940((char *)sp60,(char *)g_1d34770 + 0x20);
        FUN_001039e0(-1.0f, sp60, sp60);
        FUN_00103a48(sp20, sp20, sp60);
        FUN_00103d90(-((Cam30b260 *)g_1d34770)->rz, sp20, sp20);
        FUN_00103f78(-((Cam30b260 *)g_1d34770)->ry, sp20, sp20);
        FUN_00103e80(-((Cam30b260 *)g_1d34770)->rx, sp20, sp20);
        FUN_00103418(g_1d31fc0, g_1d31fc0, sp20);
    } else {
        FUN_00104148(g_1d31fc0, &g_3c06e0, g_3c0700, g_3c06d0);
    }
    if (g_9cb280 != 0) {
        FUN_00103418(g_1d31fc0, g_1d31fc0, g_1d31e70);
    }
    FUN_00103418(g_1d32040, g_1d31f80, g_1d31fc0);
    if (g_1d34768 != 0) {
        FUN_00104148(g_1d31fc0, &g_3c06f0, g_3c0700, g_3c06d0);
        FUN_00103cc0(sp20);
        FUN_0030b940((char *)sp60,(char *)g_1d34768 + 0x20);
        FUN_001039e0(-1.0f, sp60, sp60);
        FUN_00103a48(sp20, sp20, sp60);
        FUN_00103d90(-((Cam30b260 *)g_1d34768)->rz, sp20, sp20);
        FUN_00103f78(-((Cam30b260 *)g_1d34768)->ry, sp20, sp20);
        FUN_00103e80(-((Cam30b260 *)g_1d34768)->rx, sp20, sp20);
        FUN_00103418(g_1d31fc0, g_1d31fc0, sp20);
    } else {
        FUN_00104148(g_1d31fc0, &g_3c06e0, g_3c0700, g_3c06d0);
    }
    if (g_9cb280 != 0) {
        FUN_00103418(g_1d31fc0, g_1d31fc0, g_1d31e70);
    }
    FUN_00103418(g_1d32000, g_1d31f80, g_1d31fc0);
    if (g_1d34730 != 0) {
        int b = ((Cam30b260 *)g_1d34778)->b0;
        if (b == 0) {
            g_1d34748 = g_1d34790;
            g_1d34730 = g_1d34760;
        } else if (*(int *)g_1d34730 == b) {
            g_1d34730 += 4;
            g_1d34748 += 1;
        }
    }
    if (g_1d34728 != 0) {
        int b = ((Cam30b260 *)g_1d34770)->b0;
        if (b == 0) {
            g_1d34740 = g_1d34788;
            g_1d34728 = g_1d34758;
        } else if (*(int *)g_1d34728 == b) {
            g_1d34728 += 4;
            g_1d34740 += 1;
        }
    }
    if (g_1d34720 != 0) {
        int b = ((Cam30b260 *)g_1d34768)->b0;
        if (b == 0) {
            g_1d34738 = g_1d34780;
            g_1d34720 = g_1d34750;
        } else if (*(int *)g_1d34720 == b) {
            g_1d34720 += 4;
            g_1d34738 += 1;
        }
    }
}
