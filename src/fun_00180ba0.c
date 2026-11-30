#include "symbols.h"

typedef struct { unsigned char pad[16]; unsigned char *tbl; } Inner180;
typedef struct { unsigned char pad0[0xdc]; unsigned int f; unsigned char pad1[0x16]; unsigned char st; } Obj180;

/* actor_resolveReturnState 0x180BA0, 160 bytes */
/* desc: Takes the pending or per-member default state byte for the actor and folds some values to 2. */
unsigned char actor_resolveReturnState(Obj180 *obj)
{
    unsigned char a = (obj->f & 0x30) >> 4;
    unsigned char b = (obj->f & 0xc) >> 2;
    unsigned char r = obj->st;
    unsigned char *t = ((Inner180 *)g_sides[b].w64[1])->tbl;

    if (r == 0xff) {
        r = t[a + 4];
    } else {
        obj->st = 0xff;
    }
    switch (r) {
    case 1: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 13:
        break;
    case 0: case 2: case 3: case 10: case 12:
        r = 2;
        break;
    }
    return r;
}
