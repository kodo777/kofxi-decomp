#include "symbols.h"

typedef struct Mem18de { char pad[0x10]; struct Mem18de2 *p10; } Mem18de;
struct Mem18de2 { char pad[0xdc]; int flags; };

/* actor_getDamageSourceId 0x18DE80, 80 bytes */
/* desc: Returns the actor's id word, or the id of the side's referenced actor when the id has bits 0xc00 set. */
int actor_getDamageSourceId(struct Mem18de2 *a)
{
    int f = a->flags;
    if (f & 0xc00) {
        f = ((Mem18de *)g_sides[(unsigned)(f & 0xc) >> 2].w64[2])->p10->flags;
    }
    return f;
}
