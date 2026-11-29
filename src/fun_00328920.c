#include "symbols.h"

typedef struct { unsigned short a0, a2, a4, a6, a8, aA; short aC, aE, a10, a12, a14, a16, a18, a1A; } F328920In;

/* desc: Sprite opcode that starts a draw mode defined by four corner points and their colours. */
int director_spriteOpStartGradientQuad(F328920In *in, char *o) {
    int t;
    director_spriteStopChild(o);
    *(unsigned short *)(o + 0xD4) &= 0xF87F;
    *(unsigned short *)(o + 0xD4) |= 0x200;
    *(unsigned short *)(o + 0xEA) = in->a0;
    *(unsigned short *)(o + 0xEC) = in->a2;
    t = (in->a4 << 16) | in->a6;
    *(int *)(o + 0x104) = t;
    *(int *)(o + 0x114) = t;
    t = (in->a8 << 16) | in->aA;
    *(int *)(o + 0x124) = t;
    *(int *)(o + 0x134) = t;
    *(float *)(o + 0xF8) = in->aC;
    *(float *)(o + 0xFC) = in->aE;
    *(float *)(o + 0x118) = in->a10;
    *(float *)(o + 0x11C) = in->a12;
    *(float *)(o + 0x128) = in->a14;
    *(float *)(o + 0x12C) = in->a16;
    *(float *)(o + 0x108) = in->a18;
    *(float *)(o + 0x10C) = in->a1A;
    return 15;
}
