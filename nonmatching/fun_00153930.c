/* NON-MATCHING best attempt: best 77.9%: 'if (sx <= g_35e830[k].x)' with short sx = g_cam.scrollX read once before the k loop gives the target's slt at + hoisted lh scrollX (only the dsll32/dsra32 re-extend of sx in the found branch is still missing); vertex subtraction through 'Vtx *p = v' explicit statements 77.9% (this code); float* view p[0],p[7].. reloads but 72.1%. Remain: target reloads all 8 v[].x/y from the stack after the full stores (ours forwards), k-loop temps t-regs vs a4-a6, s-reg order (target s2=i,s3=7f0,s4=order,s5=7d0).
   2026-12-15: tried the vertex offset as a 4-trip loop: both 'p=v; for(j<4){p->x-=fx;p->y-=fy;p++;}' and 'for(j<4){v[j].x-=fx;v[j].y-=fy;}' ARE unrolled by CW and give the target's reloads of v[].x/y from the stack after the full stores, but each load/sub/store stays serialized (74.6%); the target hoists all 8 loads ahead of the stores and interleaves subs (no aliasing between the unrolled accesses). Next: unrolled loop plus something that lets the scheduler see the accesses as independent (local float temps per vertex? opt_propagation/alias pragmas?), or the explicit-statement form with a pragma that stops store->load forwarding. */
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
    short sx;
    Vtx *p;

    if (g_92f348 & 2) return;
    s1 = g_35e820;
    s6 = g_35e824;
    t = (float)g_cam.viewLeft / 896.0f;
    s7 = (int)((float)(g_cam.viewLeft + g_35e810) + t * (float)(g_35e818 - g_35e810));
    s8 = (int)((float)(g_cam.viewTop + g_35e814) + t * (float)(g_35e81c - g_35e814));
    sx = g_cam.scrollX;
    for (k = 1; k < 10; k++) {
        if (sx <= g_35e830[k].x) {
            float f = (float)(sx - g_35e82c[k].x) / (float)(g_35e830[k].x - g_35e82c[k].x);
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
        p = v;
        p[0].x -= fx; p[0].y -= fy;
        p[1].x -= fx; p[1].y -= fy;
        p[2].x -= fx; p[2].y -= fy;
        p[3].x -= fx; p[3].y -= fy;
        FUN_0031b310(v, 0, g_92ef60, order[i]);
    }
}
#pragma pop
