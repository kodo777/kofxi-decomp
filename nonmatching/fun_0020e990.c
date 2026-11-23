/* NON-MATCHING best attempt: best 85.2%: int locals for idx/a2 (lhu straight into a2, no andi) + (u16)idx casts at uses + px = ox + (p[2]+x) gained 77.4->85.2; remaining: CW still CSEs (u16)idx into one andi at the join (target keeps raw lhu in s0, andi at compare and in each branch); idx&0xffff vs cast mix adds an s-reg, static inline ent(base,u16 i) helper same 85.2%; also ba90 branch loads p[5] before the idx*12 chain in target */
#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, unsigned short a2,int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

static inline unsigned short *ent(char *base, unsigned short i)
{
    return (unsigned short *)(base + i * 12);
}

/* FUN_0020e990 0x20E990, 272 bytes */
void FUN_0020e990(char *base, unsigned short *p, int flag, int x, int y)
{
    int n, ox, oy;
    int idx;
    int a2;
    if (flag == 0) {
        a2 = p[8];
        idx = p[0];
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
