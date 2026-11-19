/* NON-MATCHING best attempt: best 99.8%: decl order c,d,a,b,f (all with inits, before x,y,e,g) fixes every register; left only p[0] lhu scheduled after p[2]/p[4] (target order p[3],p[5],p[0],p[2],p[4]). Tried: assignments separate from decls in target order (96.4%), x/y/e/g declared first (s0/s1 swap), int d + cast (98.8%), a,c,b,d,f (98.8%) */
#include "symbols.h"
#include "camera.h"

extern int math_compareOp(int a, int b, int op);
extern void FUN_00143850(void *a, int b);

/* FUN_001484d0 0x1484D0, 304 bytes
 * best 99.8%: decl order c,d,a,b,f (inits) fixes all regs; left: p[0] load scheduled
 * after p[2]/p[4] (target p[3],p[5],p[0],p[2],p[4]). Separate assignments in target
 * order: 96.4%. x,y,e,g declared first: worse (s0/s1 swap). */
int FUN_001484d0(unsigned short *p, short *q)
{
    unsigned short c = p[2];
    unsigned short d = p[4];
    short a = p[3] * 2;
    short b = p[5] * 2;
    int f = p[0];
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
