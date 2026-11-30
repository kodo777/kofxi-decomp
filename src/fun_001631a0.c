#include "symbols.h"

typedef struct Obj1631A0 {
    char pad0[4];
    float f4;
    unsigned char b8;
    char pad9[0xdc - 9];
    unsigned flags;
    char pade0[0xea - 0xe0];
    unsigned short id;
    char padec[0xf0 - 0xec];
    unsigned short f0;
} Obj1631A0;

typedef struct Task1631A0 { char pad[0x10]; Obj1631A0 *p; } Task1631A0;

extern unsigned char D_361DF0[];
extern Task1631A0 *FUN_00163290();

/* actor_createStartPartners 0x1631A0, 240 bytes */
/* desc: Creates up to two partner actors listed for the character in a table and sets their facing and draw depth. */
void actor_createStartPartners(Task1631A0 *a0)
{
    int i;
    Obj1631A0 *p = a0->p;
    int off = 0;
    Task1631A0 *r;
    for (i = 0; i < 2; i++, off += 2) {
        if ((D_361DF0 + p->id * 4)[off] != 255) {
            r = FUN_00163290(a0, (D_361DF0 + p->id * 4)[off], 0, 0);
            if (r != 0) {
                p = r->p;
                p->f0 = 0;
                if ((D_361DF0 + p->id * 4)[off + 1] != 0) {
                    p->b8 = 1;
                } else {
                    p->b8 = 2;
                }
                p->f4 = gfx_nextObjDepth(p->flags, p->b8);
            }
        }
    }
}
