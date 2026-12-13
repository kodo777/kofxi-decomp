#include "symbols.h"

typedef struct { char pad[0xD4]; unsigned short fD4; } In3235f0;
typedef struct { char pad[0x10]; In3235f0 *f10; } Obj3235f0;
typedef struct { char pad[0x12]; unsigned short f12; } R3235f0;
typedef struct {
    Obj3235f0 *p;
    int f4;
    int f8;
    char fC;
    char pad[7];
    short f14;
    short pad2;
} Ent3235f0;
extern Ent3235f0 g_1dc9410[];
extern R3235f0 *director_getCtrlSlot(int a, int b);

/* director_registerSprite 0x3235F0, 224 bytes */
int director_registerSprite(int a0, int a1, Obj3235f0 *a2, int a3)
{
    R3235f0 *r;
    Obj3235f0 *old;
    r = director_getCtrlSlot(a0, a3);
    old = g_1dc9410[a1].p;
    g_1dc9410[a1].p = a2;
    g_1dc9410[a1].f4 = a3;
    g_1dc9410[a1].f8 = a0;
    g_1dc9410[a1].fC = 1;
    g_1dc9410[a1].f14 = r->f12 - 1;
    if (old != 0) {
        old->f10->fD4 |= 0x40;
        return -1;
    }
    return 0;
}
