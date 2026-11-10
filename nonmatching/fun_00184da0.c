/* NON-MATCHING best attempt: best ~90%: regs s0/s1/s2 match with ushort v declared before p; remaining: temp for (v&0xffff) test is a0 vs target v1, and ori-chain andi 0xffff placement; int v variant over-optimises */
#include "symbols.h"
#include "scene.h"

extern int side_setH12(unsigned int a, unsigned short v);
extern unsigned short FUN_0018ade0(int a);

void FUN_00184da0(int *arg0)
{
    unsigned short v;
    unsigned char *p = (unsigned char *)arg0[4];
    unsigned int m = (*p & 0xc) >> 2;
    v = FUN_0018ade0(*p);

    if (v & 0x10) {
        v = v & 0xffcb;
        side_setH12(*p, v);
    }
    if (v & 8) {
        v = (unsigned short)(v & 0xfff7) | 0x20;
        side_setH12(*p, v);
    }
    if (v & 0x100) {
        v = v & 0xfcbf;
        side_setH12(*p, v);
    }
    if (v & 0x80) {
        v = (unsigned short)(v & 0xff7f) | 0x200;
        side_setH12(*p, v);
    }
    if (v & 0x1000) {
        v = v & 0xcbff;
        side_setH12(*p, v);
    }
    if (v & 0x800)
        side_setH12(*p, (unsigned short)(v & 0xf7ff) | 0x2000);
    *(unsigned int *)((char *)&g_sides[0].flags0c + m * 0x248) = 0;
}
