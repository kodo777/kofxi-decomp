/* NON-MATCHING best attempt: best 96.0%: only saved-reg assignment differs (target e->s2,p->s1,d(a3)->s0; ours d->s2,e->s1,p->s0) plus target extra move a3,v0 for p[4] load, suggesting d is copied after the p[3]/p[4] loads; retry tried locals in order t4,dd,t3 (copy folded), static inline slice() helper, long d with long callee param, all unchanged at 96.0%; earlier tried local alias of p, local copy of d, temp for p[4]; same issue as 0x20ba90 */
#include "symbols.h"

extern void FUN_0020a6f0(int, int, int, int, int, int, int, int, int, int, int);

/* FUN_0020b7d0 0x20B7D0, 272 bytes */
void FUN_0020b7d0(int a, int b, int w, int d, int e, unsigned short *p)
{
    int r;
    int dd = d;
    int t4 = p[4];
    FUN_0020a6f0(a, b, p[3], t4, dd, p[0], p[1], p[2], p[3], t4, e);
    FUN_0020a6f0(a + w - p[15], b, p[15], p[16], dd, p[12], p[13], p[14], p[15], p[16], e);
    r = w - p[3] - p[15];
    if (r > 0) {
        FUN_0020a6f0(a + p[3], b, r, p[10], dd, p[6], p[7], p[8], p[9], p[10], e);
    }
}
