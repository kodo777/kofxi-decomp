#include "symbols.h"

extern short *side_getPointActor(int p);
extern float math_fabsf(float x);

/* FUN_00167c40 0x167C40, 432 bytes */
int FUN_00167c40(short *a, unsigned char *b)
{
    short *o;
    int r = 0;
    int d;
    short e;
    int u;

    o = side_getPointActor(*(int *)((char *)a + 0xdc));

    if (*(short *)(b + 0x18) != 0) {
        d = (short)(int)math_fabsf((float)(o[0] - a[0]));
        if (b[0x27] & 8) {
            if (!((short)d < *(short *)(b + 0x18))) r |= 1;
        } else {
            if ((short)d <= *(short *)(b + 0x18)) r |= 1;
        }
    } else {
        r |= 1;
    }
    u = *(unsigned short *)(b + 0x14);
    if (u != 0) {
        e = (short)(0x2a0 - (unsigned short)u);
        if (b[0x27] & 1) {
            if (a[1] <= e) r |= 2;
        } else {
            if (!(a[1] < e)) r |= 2;
        }
    } else {
        r |= 2;
    }
    u = *(unsigned short *)(b + 0x16);
    if (u != 0) {
        e = (short)(0x2a0 - (unsigned short)u);
        if (b[0x27] & 4) {
            if (o[1] <= e) r |= 4;
        } else {
            if (!(o[1] < e)) r |= 4;
        }
    } else {
        r |= 4;
    }
    return !(r != 7);
}
