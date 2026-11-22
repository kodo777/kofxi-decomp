/* NON-MATCHING best attempt: best 87.9%: hs table is unsigned short (target lhu hs[s7]) and c/s1 are int (no andi on reload): 84.2->87.9. Left: callee-saved rotation (ours s0=s0[4], s1=s0ptr, s2=s1, s3=side, s4=q1[4]; target s0..s4 = s0ptr,s1,side,q1[4],s0[4]; arg1 shares s0 with s0ptr in target); ours reloads c (lq 0xd0) before q0/q1 index; s1 lbu scheduled later. Tried: declaration order (no effect), moving s1 load after q0/q1 (86.4%), short arg1 param (same code, kept) */
#include "symbols.h"
#include "camera.h"

extern float D_363ea0[4];
extern float D_363eb0[4];
extern short D_363e98[4];
extern int FUN_00189e10(int);
extern int *FUN_00189f60(int);
extern void FUN_001732c0(int, int);
extern void FUN_00185f10(int);
extern void FUN_00185eb0(int, int, int);

/* FUN_001859f0 0x1859F0, 1216 bytes */
void FUN_001859f0(unsigned char *p, short arg1)
{
    unsigned short hs[4];
    float fa[4];
    float fb[4];
    int *s0;
    int s1;
    Side *s2;
    unsigned char *s3;
    unsigned char *s4;
    Side *s6;
    unsigned char s7, s8;
    int c;
    int *q0, *q1, *q2;

    hs[0] = D_363e98[0];
    hs[1] = D_363e98[1];
    hs[2] = D_363e98[2];
    hs[3] = D_363e98[3];
    fa[0] = D_363ea0[0];
    fa[1] = D_363ea0[1];
    fa[2] = D_363ea0[2];
    fa[3] = D_363ea0[3];
    fb[0] = D_363eb0[0];
    fb[1] = D_363eb0[1];
    fb[2] = D_363eb0[2];
    fb[3] = D_363eb0[3];
    s2 = &g_sides[*p];
    s6 = &g_sides[FUN_00189e10(*p) & 0xff];
    s7 = (arg1 & 0xf0) >> 4;
    s8 = (arg1 & 0xf) + 1;
    c = g_sides[*p].b03;
    s1 = (&g_sides[*p].b28)[s8];
    q0 = ((int **)((char *)&g_sides[0].w64[2] + *p * 0x248))[c];
    q1 = ((int **)((char *)&g_sides[0].memberPtr[0] + *p * 0x248))[c];
    q2 = ((int **)((char *)&g_sides[0].w64[2] + *p * 0x248))[s1];
    s0 = ((int **)((char *)&g_sides[0].memberPtr[0] + *p * 0x248))[s1];
    s4 = (unsigned char *)s0[4];
    s3 = (unsigned char *)q1[4];
    FUN_00189f60(*(int *)(s4 + 0xdc));
    if (q0 && q1 && q2 && s0) {
        p[0xa + c] = ((int *)fb)[s7];
        *(unsigned short *)(s3 + 0x3a4) |= 0x20;
        s3[0x35d] = 0;
        s3[0x35f] = 0;
        s3[0x36d] = 0;
        s3[0x36f] = 0;
        p[0xa + s1] = ((int *)fa)[s7];
        *(short *)(s4 + 0xf2) = hs[s7];
        *(unsigned short *)(s4 + 0x3a4) = *(unsigned short *)(s4 + 0x3a4) & ~0x20;
        *(unsigned short *)(s4 + 0x3a4) = *(unsigned short *)(s4 + 0x3a4) & ~0x80;
        s4[0x35d] = 0;
        s4[0x35f] = 0;
        s4[0x36d] = 0;
        s4[0x36f] = 0;
        p[0x13] = s3[0x8c];
        FUN_001732c0(*p, 16);
        switch (s7) {
        case 0:
        case 2: {
            short d = 0x334;
            *(short *)(p + 0x14) = *(short *)((char *)s2 + 0x240);
            if (p[0x13] & 2)
                d = -0x334;
            *(short *)s4 = *(short *)(p + 0x14) + d;
            s4[0x8c] = p[0x13];
            break;
        }
        case 1: {
            short d = 0x334;
            *(short *)(p + 0x14) = *(short *)((char *)s6 + 0x240);
            if (p[0x13] & 2)
                d = -0x334;
            *(short *)s4 = *(short *)(p + 0x14) + d;
            s4[0x8c] = p[0x13];
            break;
        }
        case 3:
            s4[0x8c] = p[0x13] & ~2;
            if (*(short *)s3 < *(short *)((char *)s6 + 0x240)) {
                short t = g_cam.marginLeft;
                *(short *)(p + 0x14) = t;
                *(short *)s4 = t - 0x334;
                s4[0x8c] |= 2;
            } else {
                short t = g_cam.marginRight;
                *(short *)(p + 0x14) = t;
                *(short *)s4 = t + 0x334;
            }
            break;
        default: {
            short d = 0x334;
            *(short *)(p + 0x14) = *(short *)((char *)s2 + 0x240);
            if (p[0x13] & 2)
                d = -0x334;
            *(short *)s4 = *(short *)(p + 0x14) + d;
            s4[0x8c] = p[0x13];
            break;
        }
        }
        *(short *)(s4 + 2) = 0x2a0;
        *(int *)(s4 + 0x48) = 0;
        *(int *)(s4 + 0x4c) = 0;
        g_sides[*p].w64[0] = (int)s0;
        g_sides[*p].b03 = s1;
        g_sides[*p].h36 = 600;
        if (s7 == 3) {
            FUN_00185f10(*p);
        } else {
            FUN_00185eb0(*p, 0, s8);
        }
    }
}
