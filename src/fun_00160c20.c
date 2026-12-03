#include "symbols.h"

typedef struct {
    short a;
    unsigned short b;
} S160C20In;

typedef struct {
    char pad0[0x18];
    int v18;
    int v1c;
    int v20;
    int v24;
    int v28;
    int v2c;
    unsigned char c30;
    unsigned char c31;
    char pad32[2];
    int v34;
    int v38;
    int pad3c;
    int v40;
    int v44;
} S160C20Out;

/* actor_vecLoadVelDamped 0x160C20, 176 bytes */
/* desc: Vector op that sets a velocity and a factor, and scales the velocity by that factor. */
int actor_vecLoadVelDamped(S160C20In *in, S160C20Out *out, unsigned char mode)
{
    int a = in->a;
    switch (mode) {
    case 1:
        out->v28 = 0;
        out->v18 = a << 8;
        out->v20 = 0;
        out->v40 = 0;
        out->v34 = in->b * 2;
        out->c30 = 2;
        out->v18 = math_mulFixed16(out->v18, out->v34);
        break;
    case 2:
        out->v2c = 0;
        out->v1c = a << 8;
        out->v24 = 0;
        out->v44 = 0;
        out->v38 = in->b * 2;
        out->c31 = 2;
        out->v1c = math_mulFixed16(out->v1c, out->v38);
        break;
    }
    return 4;
}
