#include "symbols.h"
#include "actor.h"

extern int FUN_0013e7f0(void *o, int a);
extern void FUN_00140740(int a, void *o);

/* FUN_0013cfa0 0x13CFA0, 288 bytes */
void FUN_0013cfa0(Actor *o)
{
    int r;
    int i;
    int n;

    r = 0;
    i = (o->id & 0xc) >> 2;
    for (n = 0; n < g_sides[i].b05; n++) {
        if (*((unsigned char *)o + 0x25d) == (&g_sides[i].b28)[n]) {
            r = n;
            break;
        }
    }
    switch (r) {
    case 0:
        return;
    case 1:
        if (FUN_0013e7f0(o, 0)) {
            o->i214 = 1;
            FUN_00140740(9, o);
        }
        return;
    case 2:
        if (FUN_0013e7f0(o, 1)) {
            o->i214 = 1;
            FUN_00140740(10, o);
        }
        return;
    }
}
