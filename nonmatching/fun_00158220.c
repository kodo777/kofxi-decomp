/* NON-MATCHING best attempt: best 91.5%: switch(s1) tail differs (target shares 0x2c/0x29 stores via branch-likely chain 4,3,2,1; ours emits separate blocks, +20 bytes); also slti at vs v0, a4/a5 vs t0/t1 naming only. Tried struct members w/ volatile fdc, if-chain, merged cases, v-temp switch (89.7%) */
#include "symbols.h"

typedef struct E158 {
    char p0[0x8c];
    unsigned char f8c;
    char p1[0xdc - 0x8d];
    volatile unsigned fdc;
    char p2[0xf2 - 0xe0];
    unsigned short ff2;
    char p3[0xf7 - 0xf4];
    unsigned char ff7;
    char p4[0x266 - 0xf8];
    unsigned short f266;
    char p5[0x274 - 0x268];
    short f274;
    char p6[0x298 - 0x276];
    unsigned char f298;
    char p7[0x5e0 - 0x299];
    unsigned short f5e0;
    char p8[0x5e8 - 0x5e2];
    void *f5e8;
    char p9[0x60a - 0x5ec];
    unsigned short f60a;
} E158;

typedef struct O158 {
    char p0[0x10];
    E158 *e;
} O158;

extern O158 *FUN_00164aa0();
extern void FUN_0015c6f0();

/* FUN_00158220 0x158220, 608 bytes */
O158 *FUN_00158220(void *a0, O158 *a1, unsigned char *a2)
{
    E158 *s2 = a1->e;
    int s1 = *a2;
    O158 *s3;
    E158 *s0;
    O158 *o;
    short v;

    if (s1 >= 5)
        return 0;
    if (s1 == 3)
        return 0;
    s3 = FUN_00164aa0(a1, 0, FUN_0015c6f0, 0, 0, 0);
    if (s3) {
        o = ((O158 *(*)[9])&g_sideWork[0].i0c)[(s2->fdc & 0xc) >> 2][0];
        if (o) {
            E158 *t = o->e;
            if ((t->f60a & 0x100) && (t->f60a & 0xff) == 2)
                t->f5e0 |= 0x8000;
            ((O158 *(*)[9])&g_sideWork[0].i0c)[(s2->fdc & 0xc) >> 2][0] = 0;
        }
        s0 = s3->e;
        s0->f266 = (unsigned short)(4.0f * rand_unitFloat()) + 1;
        s0->ff7 = s1;
        switch (s1) {
        case 4:
            s0->f274 = 0x2c;
            break;
        case 3:
            s0->f274 = 0x2c;
            break;
        case 2:
            s0->f298 += 3;
            s0->f274 = 0x29;
            break;
        case 1:
            s0->f274 = 0x29;
            break;
        default:
            s0->f274 = 0x2c;
            break;
        }
        s0->fdc = s2->fdc & 0x3f;
        s0->fdc |= 0x10000;
        s0->f5e8 = (void *)0x35e928;
        s0->f8c &= 0xfd;
        s0->f8c |= s2->f8c & 2;
        s0->ff2 = 0xffff;
        s0->f5e0 = 0;
    }
    ((O158 *(*)[9])&g_sideWork[0].i0c)[(s2->fdc & 0xc) >> 2][0] = s3;
    return s3;
}
