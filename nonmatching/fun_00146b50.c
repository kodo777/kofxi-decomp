/* NON-MATCHING best attempt: best 96.4%: only the final compare differs; target keeps dy unextended in fv0/a0 and re-sign-extends w2 into s4 after 2nd math_fabsf (we extend dy early, +4 bytes). Tried decl order of t/a/hit, short hit, casts on compare sums (worse), dy cast */
#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *FUN_00189f60(int);
extern void FUN_00143850(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);
extern float math_fabsf(float x);

/* FUN_00146b50 0x146B50, 1168 bytes */
int FUN_00146b50(unsigned short *p, char *obj)
{
    char *t;
    short hit = 0;
    unsigned short a = p[0];
    short w1 = p[1] * *(float *)(obj + 0x90);
    short h1 = p[2] * *(float *)(obj + 0x90);
    short w2 = p[3] * *(float *)(obj + 0x90);
    short h2 = p[4] * *(float *)(obj + 0x90);
    short flag = *(short *)(p + 5);
    short qw;
    short qh;
    short x, y;
    short dx;
    short dy;
    t = *(char **)((char *)FUN_00189f60(*(int *)(obj + 0xdc)) + 0x10);
    qw = *(unsigned char *)(t + 0x357) * *(float *)(t + 0x90);
    qh = *(unsigned char *)(t + 0x358) * *(float *)(t + 0x94);
    if (*(unsigned char *)(obj + 0x8c) & 2)
        x = *(short *)obj + w1;
    else
        x = *(short *)obj - w1;
    if (*(unsigned char *)(obj + 0x8c) & 1)
        y = *(short *)(obj + 2) + h1;
    else
        y = *(short *)(obj + 2) - h1;
    dx = math_fabsf(*(short *)t - x);
    dy = math_fabsf(*(short *)(t + 2) - y);
    if (qw + w2 >= dx && qh + h2 >= dy)
        hit = 1;
    if (flag == 0 && hit == 1) {
        FUN_00143850(obj, a);
    } else if (flag == 1 && hit == 0) {
        FUN_00143850(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = x - w2;
        v[2] = x - w2;
        v[8] = x - w2;
        v[4] = x + w2;
        v[6] = x + w2;
        v[1] = y - h2;
        v[5] = y - h2;
        v[9] = y - h2;
        v[3] = y + h2;
        v[7] = y + h2;
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 6;
}
