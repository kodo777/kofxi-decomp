/* NON-MATCHING best attempt: best 77.4%: idx kept as raw lhu with andi at each use in target (ours masks at load); 6 attempts with u16/int local types, load order of p[4], u16 param on FUN_0020b7d0 did not fix arg-setup scheduling */
#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, unsigned short a2,int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

/* FUN_0020e990 0x20E990, 272 bytes */
void FUN_0020e990(char *base, unsigned short *p, int flag, int x, int y)
{
    int n, ox, oy;
    unsigned short idx;
    unsigned short a2;
    if (flag == 0) {
        a2 = p[8];
        idx = p[0];
    } else {
        idx = p[1];
        a2 = p[9];
    }
    if (idx != 0xfffe) {
        FUN_0020a510(p[6], p[7], a2, &ox, &oy, &n);
        if (n != 0) {
            int px = p[2] + x;
            int py = p[3] + y;
            unsigned short w = p[4];
            px += ox;
            py += oy;
            if (w != 0) {
                FUN_0020b7d0(px, py, w, n, p[5], (unsigned short *)(base + idx * 12));
            } else {
                FUN_0020ba90(px, py, n, p[5], (unsigned short *)(base + idx * 12));
            }
        }
    }
}
