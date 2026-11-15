/* NON-MATCHING best attempt: best 98.8%: int f=p[0] (no andi at the call) fixed q/f regs; left: b/d swapped (target b=s3,d=s4) and a in v1 instead of v0 with p[0]/p[2] load order; tried decl order f before c (96.4%), d first (92.7%) */
#include "symbols.h"
#include "camera.h"

extern int math_compareOp(int a, int b, int op);
extern void FUN_00143850(void *a, int b);

/* FUN_001484d0 0x1484D0, 304 bytes */
int FUN_001484d0(unsigned short *p, short *q)
{
    short a = p[3] * 2;
    short b = p[5] * 2;
    unsigned short c = p[2];
    int f = p[0];
    unsigned short d = p[4];
    short x, y;
    int e, g;
    if (p[1] != 0) {
        x = q[0] - g_stage.marginLeft;
        y = g_stage.marginBottom - q[1];
    } else {
        x = q[0] - g_cam.marginLeft;
        y = g_cam.marginBottom - q[1];
    }
    e = math_compareOp(x, a, c) & 0xffff;
    g = math_compareOp(y, b, d) & 0xffff;
    if (e != 0 && g != 0) {
        FUN_00143850(q, f);
    }
    return 6;
}
