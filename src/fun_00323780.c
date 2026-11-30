#include "symbols.h"

typedef struct { char b[16]; int p10; } Inner;
typedef struct { Inner *obj; int a; int b; int c[3]; } Ent24;
extern Ent24 g_1dc9410[];
extern void director_clearSpriteSlot(Ent24 *p);

typedef struct { char b[0xD4]; unsigned short fl; } Obj;
typedef struct { char b[16]; Obj *o; } Hold;

/* director_killCtrlSprites 0x323780, 160 bytes */
/* desc: Flags for removal and clears every sprite slot owned by the given control slot and bank. */
void director_killCtrlSprites(int a, int b)
{
    int i;
    Ent24 *e = g_1dc9410;
    for (i = 0; i < 512; i++, e++) {
        if (a == e->b && b == e->a) {
            if (e->obj != 0) {
                Obj *o = ((Hold *)e->obj)->o;
                o->fl |= 0x40;
            }
            director_clearSpriteSlot(e);
        }
    }
}
