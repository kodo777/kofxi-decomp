/* NON-MATCHING best attempt: best 98.8%: pragma opt_dead_assignments off + unsigned short idx (was int) + idx=p[0] before a2=p[8] in flag==0 branch, static inline ent(base,u16 i) helper kept (inlining it by hand drops to 85.3%): 85.2->98.8, same length; remaining: b7d0 branch does andi idx before andi w (target: andi a2,w first), ba90 branch ent temp lands in a4/v1 instead of v1/v0 with p[5] lhu into v0 not t0 (arg-order/scheduling); try w as unsigned short local, ent args order, or passing p[5] via a temp */
#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, unsigned short a2,int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

static inline unsigned short *ent(char *base, unsigned short i)
{
    return (unsigned short *)(base + i * 12);
}

/* FUN_0020e990 0x20E990, 272 bytes */
#pragma push
#pragma opt_dead_assignments off
void FUN_0020e990(char *base, unsigned short *p, int flag, int x, int y)
{
    int n, ox, oy;
    unsigned short idx;
    int a2;
    if (flag == 0) {
        idx = p[0];
        a2 = p[8];
    } else {
        idx = p[1];
        a2 = p[9];
    }
    if ((unsigned short)idx != 0xfffe) {
        FUN_0020a510(p[6], p[7], a2, &ox, &oy, &n);
        if (n != 0) {
            int px = ox + (p[2] + x);
            int py = oy + (p[3] + y);
            int w = p[4];
            if (w != 0) {
                FUN_0020b7d0(px, py, w, n, p[5], ent(base, idx));
            } else {
                FUN_0020ba90(px, py, n, p[5], ent(base, idx));
            }
        }
    }
}
#pragma pop
