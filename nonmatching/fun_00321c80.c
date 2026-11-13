/* NON-MATCHING best attempt: best 95.3%: only the prologue differs (target computes k&0xff into a0 interleaved with the lhu 0x2400 test and andi 0xff twice; ours masks a2 at entry and has an extra andi). Tried d outside/inside the if, extra uchar copy, int k, inline helper, & 0xff. */
#include "symbols.h"

extern int FUN_00161010(int a, int b);

typedef struct S321c80 {
    short x;
    short y;
    int pad4;
    int v8;
    int vc;
    int v10;
    int v14;
    int v18;
    int v1c;
    unsigned char v20;
    unsigned char v21;
    char pad22[2];
    int v24;
    int v28;
    int pad2c[3];
    int v38;
    int v3c;
} S321c80;

/* FUN_00321c80 0x321C80, 576 bytes */
static inline unsigned char mix(unsigned char k)
{
    return (k & 3) ^ ((k >> 6) & 3);
}

void FUN_00321c80(S321c80 *o, short *p, unsigned char k)
{
    unsigned char d = mix(k);
    if (!(((unsigned short *)p)[4] & 0x2400)) {
        int s1, s0;
        unsigned char d2 = d;
        if (d2 & 2) {
            o->x += (short)(o->v8 * 2);
        } else {
            o->x -= (short)(o->v8 * 2);
        }
        o->v8 = 0;
        {
            int t = (o->x << 16) + o->v38;
            if (d2 & 2) {
                s1 = t + o->v10 * 2;
            } else {
                s1 = t - o->v10 * 2;
            }
        }
        if (o->v20 & 2) {
            o->v10 = FUN_00161010(o->v10, o->v24);
        } else if (o->v20 & 1) {
            o->v10 = o->v10 + o->v18;
        }
        o->v38 = s1 % 0x10000;
        o->x = s1 / 0x10000;
        if (d2 & 1) {
            o->y += (short)(o->vc * 2);
        } else {
            o->y -= (short)(o->vc * 2);
        }
        o->vc = 0;
        {
            int t = (o->y << 16) + o->v3c;
            if (d2 & 1) {
                s0 = t + o->v14 * 2;
            } else {
                s0 = t - o->v14 * 2;
            }
        }
        if (o->v21 & 2) {
            o->v14 = FUN_00161010(o->v14, o->v28);
        } else if (o->v21 & 1) {
            o->v14 = o->v14 + o->v1c;
        }
        o->v3c = s0 % 0x10000;
        o->y = s0 / 0x10000;
    }
}
