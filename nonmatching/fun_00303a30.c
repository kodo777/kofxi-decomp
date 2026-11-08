/* NON-MATCHING best attempt: best 99.1%: regs/size match (declare float y,x before use); only schedule differs: target loads g_9bdb30 + p[2] first, ours loads g_9bdb2c + p[3] first. Tried temp order, decl order, inlined exprs */
#include "symbols.h"

extern long fptodp(float f);                 /* 0x1224C0 */
extern float math_fabsf(float f);            /* 0x12EFB0 */
extern void FUN_00314430(int, long, long, long, long, long, int);

void FUN_00303a30(float *p) {
    float y, x, dx;
    long a, b, c, d;
    x = p[2];
    dx = x - (float)g_9bdb30;
    y = p[3] - (float)g_9bdb2c;
    a = fptodp(dx);
    b = fptodp(y);
    c = fptodp(p[4]);
    d = fptodp(math_fabsf(x - p[16]) / 2.0f);
    FUN_00314430(*(int *)(p + 7), 0x3FF0000000000000L, a, b, c, d, 56);
}
