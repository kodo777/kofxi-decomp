/* NON-MATCHING best attempt: best 77.2% (was 75.2%): pragma opt_foldconstants off kept; hw/hh as int (not short) removes the extra sign-extend after /2; reading g_cam.scrollX directly in the k loop (no short sx local) reproduces the target's dsll32/dsra32 re-extend in the found branch (attempt 2, length 2 words off) but the attempt-3 build reloads lh scrollX inside the branch again; fx/fy computed before the vertex stores puts the g_cam+0x14/0x18 loads early like the target; vertex '-= fx/fy' as 8 explicit statements gives 77.2% but is 11 words shorter (target reads v[] back from the stack and loads all 8 before subtracting, so the j-loop form is probably right and the stores need another shape). Remain: k-loop temps in t-regs (t3/t2/t0) vs ours a6/a5/a4, slt into at, s-reg order (target s2=i,s3=7f0,s4=order,s5=7d0; ours reversed), vertex load/sub schedule */
#include "symbols.h"
#include "camera.h"

typedef struct { short x, y; } Kf;
typedef struct { float x, y, z, u, v; unsigned int col; int pad; } Vtx;

extern float g_35e7d0[7];
extern float g_35e7f0[7];
extern int g_35e810, g_35e814, g_35e818, g_35e81c, g_35e820, g_35e824;
extern Kf g_35e82c[];
extern Kf g_35e830[];
extern Kf g_35e82e[], g_35e832[], g_35e836[];
extern void gfx_bindTextureStub(char *s);
extern void gfx_setDrawFlagsStub(int n);

/* FUN_00153930 0x153930, 1424 bytes */
#pragma push
#pragma opt_foldconstants off
void FUN_00153930(unsigned char alpha)
{
    Vtx v[4];
    int order[7] = {0, 0, 0, 3, 0, 1, 2};
    float tbl[4][4] = {
        {0.0f, 0.0f, 64.0f, 64.0f}, {0.0f, 136.0f, 128.0f, 128.0f},
        {136.0f, 0.0f, 128.0f, 128.0f}, {0.0f, 0.0f, 64.0f, 64.0f}
    };
    float z = 11.8f;
    int s1, s6, s7, s8, i, k;
    unsigned int col;
    float t;

    if (g_92f348 & 2) return;
    s1 = g_35e820;
    s6 = g_35e824;
    t = (float)g_cam.viewLeft / 896.0f;
    s7 = (int)((float)(g_cam.viewLeft + g_35e810) + t * (float)(g_35e818 - g_35e810));
    s8 = (int)((float)(g_cam.viewTop + g_35e814) + t * (float)(g_35e81c - g_35e814));
    for (k = 1; k < 10; k++) {
        if (g_35e830[k].x >= g_cam.scrollX) {
            float f = (float)(g_cam.scrollX - g_35e82c[k].x) / (float)(g_35e830[k].x - g_35e82c[k].x);
            if (g_35e832[k].x < 0)
                alpha = (float)g_35e82e[k].x + f * (float)(g_35e836[k].x - g_35e82e[k].x);
            else
                alpha = g_35e832[k].x;
            break;
        }
    }
    s7 -= s1;
    s8 -= s6;
    col = (alpha << 24) | 0xffffff;
    gfx_bindTextureStub(s_35e7c0);
    gfx_setDrawFlagsStub(0x2000);
    for (i = 0; i < 7; i++) {
        int cx, cy, j;
        int hw, hh;
        short x0, x1, y0, y1;
        float fx, fy;
        z += 0.01f;
        cx = (int)((float)s1 + (float)s7 * g_35e7d0[i]);
        cy = (int)((float)s6 + (float)s8 * g_35e7d0[i]);
        hw = (short)(int)(g_35e7f0[i] * tbl[order[i]][2]) / 2;
        x0 = cx - hw;
        x1 = cx + hw;
        hh = (short)(int)(g_35e7f0[i] * tbl[order[i]][3]) / 2;
        y0 = cy - hh;
        y1 = cy + hh;
        fx = (float)(g_cam.viewLeft + 0x140);
        fy = (float)(g_cam.viewTop + 0xf0);
        v[0].x = x0; v[0].y = y0; v[0].z = z;
        v[0].u = 0; v[0].v = 0; v[0].col = col; v[0].pad = 0;
        v[1].x = x0; v[1].y = y1; v[1].z = z;
        v[1].u = 0; v[1].v = 1.0f; v[1].col = col; v[1].pad = 0;
        v[2].x = x1; v[2].y = y0; v[2].z = z;
        v[2].u = 1.0f; v[2].v = 0; v[2].col = col; v[2].pad = 0;
        v[3].x = x1; v[3].y = y1; v[3].z = z;
        v[3].u = 1.0f; v[3].v = 1.0f; v[3].col = col; v[3].pad = 0;
        v[0].x -= fx; v[0].y -= fy;
        v[1].x -= fx; v[1].y -= fy;
        v[2].x -= fx; v[2].y -= fy;
        v[3].x -= fx; v[3].y -= fy;
        FUN_0031b310(v, 0, g_92ef60, order[i]);
    }
}
#pragma pop
