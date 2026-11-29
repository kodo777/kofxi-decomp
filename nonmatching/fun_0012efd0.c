/* NON-MATCHING best attempt: best 94.6%: optsweep hint opt_repositioncode on is WRONG here (94.3 -> 40.2%, ours 2 words longer), dropped. Flag param a2 as unsigned char (target li via daddiu) -> 94.6%, length now equal (1684). remaining: (1) flag still in v1 not a2, 0x40000/0x20000/0x10000 beq+nop vs our beql+andi a0,s1 hoisted; next try a separate unsigned char local for the flag with int a2 param unused, decl position. (2) case 3: k=U8(665)%3 as unsigned char (target andi v0,0xff in beq delay, b3 loaded per body). (3) case 2: ori v1,v1,1 then lbu b9 before sb 666; try temp of U8(666). (4) t>>1 srl vs sra: unsigned t / cast. (2)-(4) not tried this round (3-attempt limit). */
#pragma divbyzerocheck on
#include "symbols.h"
#include "divcheck.h"

typedef struct TblEnt3ec {
    unsigned char b0, b1, b2, b3;
    unsigned char *p;
    unsigned char b8, b9, b10, b11;
} TblEnt3ec;

extern TblEnt3ec g_3dc1c0[];
extern short g_4121f0[];
extern char g_411d20[];
extern char g_411df0[];
extern int side_getMemberActor(int a);
extern unsigned char FUN_0012e830(unsigned short a, unsigned char b);
extern float math_fabsf(float x);

#define U8(o) (*(unsigned char *)(self + (o)))
#define U16(o) (*(unsigned short *)(self + (o)))
#define S32(o) (*(int *)(self + (o)))
#define TBL(s) (g_sides[((s) & 0xc) >> 2].member[((s) & 0x30) >> 4].m01)

/* FUN_0012efd0 0x12EFD0, 1696 bytes */
#pragma push
#pragma opt_repositioncode off
char *FUN_0012efd0(char *self, char *out, unsigned char a2, unsigned char kind)
{
    unsigned short s6;
    int s7 = 0;
    TblEnt3ec *s3;
    unsigned int s2;
    unsigned char s1 = out[19];
    char *s0 = 0;
    int v;
    unsigned char r;
    int bit;
    int k;
    unsigned char *q;

    if (!(U8(666) & 1)) {
        if (U16(660) != U16(658)) {
            U16(662) = 0;
            U8(665) = 0;
            U8(667) = 0;
            S32(196) = 0;
            S32(200) = 0;
            S32(204) = 0;
            S32(208) = 0;
        }
    }
    if (kind == 30) {
        char *o = (char *)side_getMemberActor(S32(220));
        U8(665) = *(unsigned char *)(o + 665);
        s3 = (TblEnt3ec *)((char *)g_3dc1c0 + *(unsigned short *)(o + 658) * 12);
    } else {
        s3 = &g_3dc1c0[kind];
    }
    if ((S32(220) & 0x1e03c00) && (U16(1506) & 0x8000)) {
        s2 = U16(1506) & 0x3f;
        v = TBL(s2);
    } else if (S32(220) & 0x1e08000) {
        char *o = (char *)side_getMemberActor(S32(220));
        s2 = *(int *)(o + 220);
        v = *(unsigned short *)(o + 234);
    } else {
        s2 = S32(220);
        v = U16(234);
    }
    if (v != TBL(s2)) {
        s2 = (s2 & -256) | U8(228);
        s7 = 0xc00;
    }
    r = FUN_0012e830(v, s1);
    bit = (r >> 7) & 1;
    switch (s2 & -256) {
    case 0x80000:
        s1 &= 0xf;
        a2 = 0;
        break;
    case 0x10000:
    case 0x20000:
    case 0x40000:
        a2 = 0;
        s0 = (char *)g_411de0 + (s1 << 5);
        break;
    case 0x4000:
        a2 = 0;
        break;
    case 0x100000:
        s1 = 0;
        a2 = 1;
        s6 = ((s2 & 0x30) >> 4) + ((s2 & 0xc) >> 2) * 3;
        break;
    default:
        s1 &= 0xf;
        a2 = 1;
        s6 = ((s2 & 0x30) >> 4) + ((s2 & 0xc) >> 2) * 3;
        break;
    }
    if (a2 != 0) {
        if (bit == 0) {
            *(int *)(out + 4) = 0;
            s0 = (char *)&g_4121f0[s7 + (s1 * 16 + s6 * 256)];
        } else {
            switch (s3->b1) {
            case 0:
                *(int *)(out + 4) = 0;
                s0 = (char *)&g_4121f0[s7 + (s1 * 16 + s6 * 256)];
                break;
            case 1:
                k = s3->b2;
                *(int *)(out + 4) = 0;
                switch (k) {
                case 0:
                    s0 = (char *)&g_4121f0[s7 + (s3->b3 * 16 + s6 * 256)];
                    break;
                case 1:
                    s0 = g_411df0 + (s3->b3 << 5);
                    break;
                case 2:
                    s0 = g_411d20 + (s3->b3 << 5);
                    break;
                }
                break;
            case 2:
                *(int *)(out + 4) = 0;
                if (!(U8(666) & 1)) {
                    U8(666) |= 1;
                    if (U8(667) % s3->b9 == 0) {
                        U8(665) = U8(665) + 1;
                    }
                    U8(667) = U8(667) + 1;
                }
                q = s3->p + (U8(665) % s3->b8 & 0xff) * 2;
                switch (q[0]) {
                case 0:
                    if (q[1] != 0xff) {
                        s0 = (char *)&g_4121f0[s7 + (q[1] * 16 + s6 * 256)];
                    } else {
                        s0 = (char *)&g_4121f0[s7 + (s1 * 16 + s6 * 256)];
                    }
                    break;
                case 1:
                    s0 = g_411df0 + (q[1] << 5);
                    break;
                case 2:
                    s0 = g_411d20 + (q[1] << 5);
                    break;
                }
                break;
            case 3:
                if (!(U8(666) & 1)) {
                    U8(665) = U8(665) + 1;
                }
                k = U8(665) % 3;
                switch (s3->b2) {
                case 0:
                    s0 = (char *)&g_4121f0[s7 + (s3->b3 * 16 + s6 * 256)];
                    break;
                case 1:
                    s0 = g_411df0 + (s3->b3 << 5);
                    break;
                case 2:
                    s0 = g_411d20 + (s3->b3 << 5);
                    break;
                }
                if ((k & 0xff) == 1) {
                    unsigned char t;
                    if (!(U8(666) & 1)) {
                        U16(662) = U16(662) + 10;
                        U16(662) = U16(662) % 360;
                    }
                    t = math_fabsf(200.0f * math_sinDeg(U16(662)));
                    *(int *)(out + 4) = (t << 16) | ((t >> 1) << 8);
                }
                if (!(U8(666) & 1)) {
                    U8(666) = U8(666) | 1;
                }
                break;
            }
        }
    }
    S32(196) = *(int *)(out + 4);
    S32(200) = *(int *)(out + 4);
    S32(204) = *(int *)(out + 4);
    S32(208) = *(int *)(out + 4);
    return s0;
}
#pragma pop
