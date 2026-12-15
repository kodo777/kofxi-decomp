/* NON-MATCHING best attempt: best 97.0%: int local flag a2 (param int p2 unused) drops the extra andi (1684 bytes = target); in case 0x40000 put a2 = 0 after s0 = g_411de0+... (96.8->97.0). Left: flag n34 coloured #12 (degree 29 > k=25) so gets v1 not a2 -> 0x40000 shared block beql+copied andi vs beq+nop, arm temps a1/a0 vs v1; case 2 v0/v1 swap. Tried: ushort local, uchar param (both +andi, 96.9%), flag decl first/last (no change). Target daddiu for li 1 suggests uchar/ushort flag yet no andi at beqzl: try uninitialised uchar local whose test is folded, or lowering the flag's degree */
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

/* FUN_0012efd0 0x12EFD0, 1696 bytes
 * 96.8% (2026-12-12): unsigned char k3 (case 3 andi in beq slot), t/2 (srl), c = s3->b9 read before the 666 store fixed.
 * 97.0% (2026-12-15): int local flag a2 (unused int param p2) removes the andi (1684 bytes); in case 0x40000 write a2 = 0 AFTER s0.
 * Left: flag coloured early (#12, degree 29 > k) so it takes v1 not a2; 0x40000 beql vs beq+nop; case 2 v0/v1 swap.
 * Tried: ushort local / uchar param flag (+andi, 96.9%), flag declaration first/last (no change). */
#pragma push
#pragma opt_repositioncode off
char *FUN_0012efd0(char *self, char *out, int p2, unsigned char kind)
{
    int a2;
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
    unsigned char k3;
    int c;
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
        s0 = (char *)g_411de0 + (s1 << 5);
        a2 = 0;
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
                    c = s3->b9;
                    U8(666) |= 1;
                    if (U8(667) % c == 0) {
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
                k3 = U8(665) % 3;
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
                if (k3 == 1) {
                    unsigned char t;
                    if (!(U8(666) & 1)) {
                        U16(662) = U16(662) + 10;
                        U16(662) = U16(662) % 360;
                    }
                    t = math_fabsf(200.0f * math_sinDeg(U16(662)));
                    *(int *)(out + 4) = (t << 16) | ((t / 2) << 8);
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
