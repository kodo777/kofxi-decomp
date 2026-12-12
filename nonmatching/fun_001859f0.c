/* NON-MATCHING best attempt: best 94.7%: scheduler rule part: the remaining diff is not scheduling (the order of the remaining words matches except the early *p*0x248 index for s2, which ours hoists among the hs[] loads; residue probe says up to 95.07% from layout) but callee-saved colouring: ours s0=s0[4] s1=s0ptr s2=s1 s3=side s4=q1[4], target s0=s0ptr (shares s0 with arg1) s1=s1 s2=side s3=q1[4] s4=s0[4]. Tried 2026-12-12 with no effect: opt_propagation off (identical 94.7%), declaring s4 last; worse: s0 load before q2 (91.8%, it reorders the table loads). Earlier: s3/s4 assignment order swapped, s4 re-derived from the table. Untried: opt_common_subs off, s4 as a CSE'd expression instead of a local, permuter. */
#include "symbols.h"
#include "camera.h"

extern float D_363ea0[4];
extern float D_363eb0[4];
extern short D_363e98[4];
extern int side_getOpponentIndex(int);
extern int *side_getOpponentPointTask(int);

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
    s6 = &g_sides[side_getOpponentIndex(*p) & 0xff];
    s7 = (arg1 & 0xf0) >> 4;
    s8 = (arg1 & 0xf) + 1;
    s1 = (&g_sides[*p].b28)[s8];
    c = g_sides[*p].b03;
    q0 = ((int **)((char *)&g_sides[0].w64[2] + *p * 0x248))[c];
    q1 = ((int **)((char *)&g_sides[0].memberPtr[0] + *p * 0x248))[c];
    q2 = ((int **)((char *)&g_sides[0].w64[2] + *p * 0x248))[s1];
    s0 = ((int **)((char *)&g_sides[0].memberPtr[0] + *p * 0x248))[s1];
    s4 = (unsigned char *)s0[4];
    s3 = (unsigned char *)q1[4];
    side_getOpponentPointTask(*(int *)(s4 + 0xdc));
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
        pad_clearSlotFlags(*p, 16);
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
            side_rotateMemberOrder(*p);
        } else {
            side_swapMemberOrder(*p, 0, s8);
        }
    }
}
