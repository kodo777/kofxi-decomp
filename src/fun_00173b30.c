#include "symbols.h"

typedef struct S173b30 {
    int f0;
    char pad4[4];
    unsigned short f8;
    unsigned short fA;
    unsigned short fC;
    unsigned short fE;
    unsigned char f10;
    unsigned char f11;
    unsigned char f12;
    unsigned char f13;
    unsigned char f14;
    unsigned char f15;
    char pad16[2];
    unsigned char f18;
    unsigned char f19;
    unsigned char f1A;
    unsigned char f1B;
    unsigned char f1C;
    char pad1D[9];
    unsigned short f26;
} S173b30;

/* desc: Sets one sprite layer record to its default field values. */
int actor_initSpriteLayer(S173b30 *p)
{
    p->f10 = 1;
    p->f11 = 0;
    p->f8 = 0xffff;
    p->f12 = 0;
    p->fA = 0;
    p->fC = 0;
    p->fE = 0;
    p->f13 = 0;
    p->f14 = 0;
    p->f15 = 0;
    p->f0 = 0;
    p->f18 = 0;
    p->f19 = 0;
    p->f1A = 0;
    p->f1B = 0;
    p->f1C = 0xff;
    p->f26 = 0;
    return 0;
}
