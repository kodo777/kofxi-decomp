#include "symbols.h"
typedef struct TblEnt3ec {
    unsigned char b0, b1, b2, b3;
    unsigned char *p;
    unsigned char b8, b9, b10, b11;
} TblEnt3ec;
extern const TblEnt3ec g_3dc1c0[];
typedef struct { char pad[658]; unsigned char idx; } S12ef50;
#pragma divbyzerocheck on
#include "divcheck.h"
extern short g_4121f0[];
extern char g_411d20[];
extern char g_411df0[];
#define U8(o) (*(unsigned char *)(self + (o)))
#define U16(o) (*(unsigned short *)(self + (o)))
#define S32(o) (*(int *)(self + (o)))
#define TBL(s) (g_sides[((s) & 0xc) >> 2].member[((s) & 0x30) >> 4].m01)
extern int side_getMemberActor(int a);
extern unsigned char actor_getPaletteRowFlags(unsigned short a, unsigned char b);
void actor_setColorEffectByPriority(S12ef50 *a, int b);
void array_setS16(short *arr, int idx, short val);
float math_fabsf(float x);
char *actor_selectPalette(char *self, char *out, unsigned char a2, unsigned char kind);

/* actor_setColorEffectByPriority 0x12EF50, 80 bytes */
/* desc: Replaces the current color effect index only if the new table entry's value is at least the current one's. */
void actor_setColorEffectByPriority(S12ef50 *a, int b)
{
    if (g_3dc1c0[a->idx].b0 <= g_3dc1c0[b].b0)
        *(short *)&a->idx = b;
}
/* array_setS16 0x12EFA0, 16 bytes */
void array_setS16(short *arr, int idx, short val)
{
    arr[idx] = val;
}
/* math_fabsf 0x12EFB0, 32 bytes */
float math_fabsf(float x)
{
    if (x > 0.0f) {
        return x;
    }
    return -x;
}
/* actor_selectPalette 0x12EFD0, 1696 bytes
 * What decided it: the flag is the unsigned char 3rd parameter reused, tested as `if (a2)` (no andi) and set last in each case
 * (after s0/s6: fewer interferences, so it is coloured late and gets a2); the g_3dc1c0 table is const, so CW may load s3->b9
 * ahead of the store to 666. */
#pragma push
#pragma opt_repositioncode off
/* desc: Returns the palette for a sprite layer from the actor's id, palette row and active colour effect, stepping animated
 * effects and setting the added colour. */
char *actor_selectPalette(char *self, char *out, unsigned char a2, unsigned char kind)
{
    unsigned short s6;
    int s7 = 0;
    const TblEnt3ec *s3;
    unsigned int s2;
    unsigned char s1 = out[19];
    char *s0 = 0;
    int v;
    unsigned char r;
    int bit;
    int k;
    unsigned char k3;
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
        s3 = (const TblEnt3ec *)((char *)g_3dc1c0 + *(unsigned short *)(o + 658) * 12);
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
    r = actor_getPaletteRowFlags(v, s1);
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
        s6 = ((s2 & 0x30) >> 4) + ((s2 & 0xc) >> 2) * 3;
        a2 = 1;
        break;
    default:
        s1 &= 0xf;
        s6 = ((s2 & 0x30) >> 4) + ((s2 & 0xc) >> 2) * 3;
        a2 = 1;
        break;
    }
    if (a2) {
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
