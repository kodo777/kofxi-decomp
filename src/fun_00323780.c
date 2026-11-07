#include "symbols.h"

typedef struct { char b[16]; int p10; } Inner;
typedef struct { Inner *obj; int a; int b; int c[3]; } Ent24;
extern Ent24 g_1dc9410[];
extern void FUN_00322b40(Ent24 *p);

typedef struct { char b[0xD4]; unsigned short fl; } Obj;
typedef struct { char b[16]; Obj *o; } Hold;

/* FUN_00323780 0x323780, 160 bytes */
void FUN_00323780(int a, int b)
{
    int i;
    Ent24 *e = g_1dc9410;
    for (i = 0; i < 512; i++, e++) {
        if (a == e->b && b == e->a) {
            if (e->obj != 0) {
                Obj *o = ((Hold *)e->obj)->o;
                o->fl |= 0x40;
            }
            FUN_00322b40(e);
        }
    }
}
