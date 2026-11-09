/* NON-MATCHING best attempt: best 95.2%: only the first call's arg scheduling differs (target: lbu a1; jal FUN_001635f0; lw a0,0xdc(v0) in delay slot; ours hoists lw a0 before jal). Tried inline args, locals, order swaps. Rest matches (if/else inverted layout, unsigned srl, v+idx order) */
#include "symbols.h"

extern void FUN_00163940(int);
extern void FUN_00163a50(int);
extern int *FUN_001635f0(int a, int b);
extern void FUN_00163630(void *p);
extern int FUN_00189ef0(int a);
extern void FUN_0018b4f0(void *p);
extern int FUN_00149df0(void *p);
extern void FUN_0016af30(void *p);
extern int cam_outcode(void *p);

/* FUN_001637f0 0x1637F0, 336 bytes */
void FUN_001637f0(int *a)
{
    char *s0;
    int v;
    int t;
    short r;

    int *r0 = (int *)a[4];
    unsigned char b = *(unsigned char *)((char *)r0 + 1521);
    s0 = (char *)FUN_001635f0(r0[55], b)[4];
    FUN_00189f20(*(int *)(s0 + 220));
    FUN_0018b4f0(s0);
    v = FUN_00189ef0((*(unsigned int *)(s0 + 220) & 0xc) >> 2);
    if (*(signed char *)(s0 + 1404) >= 0) {
        scene_change(FUN_00163a50, (int)a);
    } else {
        if (*(unsigned char *)(((*(unsigned int *)(s0 + 220) & 0x30) >> 4) + v + 4) == 5) {
            if (cam_outcode(s0)) {
                scene_change(FUN_00163940, (int)a);
                *(int *)(s0 + 624) |= 4;
                *(unsigned short *)(s0 + 932) |= 0x80;
                *(short *)(s0 + 242) = 11;
            }
        } else {
            *(int *)(s0 + 624) &= ~4;
            *(unsigned short *)(s0 + 932) &= 0xff7f;
        }
    }
    FUN_00163630(s0);
    r = FUN_00149df0(s0);
    if (r != -1) {
        *(unsigned short *)(s0 + 240) = r;
        FUN_0016af30(s0);
    } else {
        t = *(unsigned short *)(s0 + 242);
        if (t != 0xffff) {
            *(unsigned short *)(s0 + 240) = t;
            FUN_0016af30(s0);
        }
    }
}
