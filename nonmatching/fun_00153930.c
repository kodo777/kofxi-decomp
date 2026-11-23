/* NON-MATCHING best attempt: best 75.2% (was 66.7%): fixes: function takes an arg (a0 live, register offset gone: alpha = unsigned char param, read on the loop-miss path), key loop compares g_35e830[k] not [k+1], x0/x1 computed before hh as short locals, s7/s8 '-= s1/s6' after the k loop, vertex offset subtraction as j-loop. Remain: k-loop temps in t-regs (t3/t2/t0) vs ours a6/a2/a4, sx re-sign-extended (dsll32/dsra32) in found branch and slt into at, s-reg order (target s2=i,s3=7f0,s4=order,s5=7d0), vertex store schedule (zeros/col before floats), hh mul.s/sign-extend order */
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
extern void FUN_0019f340(char *s);
extern void FUN_0019f290(int n);

/* FUN_00153930 0x153930, 1424 bytes */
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
    short sx;
    float t;

    if (g_92f348 & 2) return;
    s1 = g_35e820;
    s6 = g_35e824;
    t = (float)g_cam.viewLeft / 896.0f;
    s7 = (int)((float)(g_cam.viewLeft + g_35e810) + t * (float)(g_35e818 - g_35e810));
    s8 = (int)((float)(g_cam.viewTop + g_35e814) + t * (float)(g_35e81c - g_35e814));
    sx = g_cam.scrollX;
    for (k = 1; k < 10; k++) {
        if (g_35e830[k].x >= sx) {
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
    FUN_0019f340(s_35e7c0);
    FUN_0019f290(0x2000);
    for (i = 0; i < 7; i++) {
        int cx, cy, j;
        short hw, hh, x0, x1, y0, y1;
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
        v[0].x = x0; v[0].y = y0; v[0].z = z;
        v[0].u = 0; v[0].v = 0; v[0].col = col; v[0].pad = 0;
        v[1].x = x0; v[1].y = y1; v[1].z = z;
        v[1].u = 0; v[1].v = 1.0f; v[1].col = col; v[1].pad = 0;
        v[2].x = x1; v[2].y = y0; v[2].z = z;
        v[2].u = 1.0f; v[2].v = 0; v[2].col = col; v[2].pad = 0;
        v[3].x = x1; v[3].y = y1; v[3].z = z;
        v[3].u = 1.0f; v[3].v = 1.0f; v[3].col = col; v[3].pad = 0;
        fx = (float)(g_cam.viewLeft + 0x140);
        fy = (float)(g_cam.viewTop + 0xf0);
        for (j = 0; j < 4; j++) {
            v[j].x -= fx;
            v[j].y -= fy;
        }
        FUN_0031b310(v, 0, g_92ef60, order[i]);
    }
}
