/* NON-MATCHING best attempt: best 99.9%: only c.eq.s operand order on the sqrt==0 compare differs (target c.eq fv1,fv0; ours fv0,fv1). Tried d!=0, 0.0f!=d, !(d==0), !(0.0f==d). Needed: sqrtf extern, (t&0xffff) int, nested ifs with zero block last, ternary sign flips, unsigned f, switch cases 0,1,2 */
#include "symbols.h"

extern float sqrtf(float);
extern int floatToFixed16(float);
extern float FUN_001427d0(float, float);

int FUN_00142bb0(char *p)
{
    int t = *(int *)(p + 0x68) * 2;
    float a = (short)(t >> 16) + (float)(t & 0xffff) / 65536.0f;
    float dx = *(short *)(p + 0x88) - *(short *)(p + 0);
    float dy = *(short *)(p + 0x8a) - *(short *)(p + 2);
    if (dx == 0.0f && dy == 0.0f) {
        *(int *)(p + 0x18) = 0;
        *(int *)(p + 0x1c) = 0;
    } else {
        float d = sqrtf(dx * dx + dy * dy);
        if (!(0.0f == d)) {
            unsigned f =*(unsigned char *)(p + 0x8c);
            float x, y;
            if (d <= a)
                a = d;
            a = a / d;
            x = dx * a / 2.0f;
            y = dy * a / 2.0f;
            x = (f & 2) ? x : -x;
            *(int *)(p + 0x18) = floatToFixed16(x);
            y = (f & 1) ? y : -y;
            *(int *)(p + 0x1c) = floatToFixed16(y);
        } else {
            *(int *)(p + 0x18) = 0;
            *(int *)(p + 0x1c) = 0x10000;
        }
    }
    *(float *)(p + 0x78) = FUN_001427d0(dx, dy);
    *(int *)(p + 0x20) = 0;
    *(int *)(p + 0x24) = 0;
    *(char *)(p + 0x30) = 0;
    *(char *)(p + 0x31) = 0;
    switch (*(unsigned char *)(p + 0x64)) {
    case 0: break;
    case 1: *(int *)(p + 0x1c) = 0; break;
    case 2: *(int *)(p + 0x18) = 0; break;
    }
    return 0;
}
