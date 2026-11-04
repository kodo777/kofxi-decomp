#include "symbols.h"

typedef struct Mem18de { char pad[0x10]; struct Mem18de2 *p10; } Mem18de;
struct Mem18de2 { char pad[0xdc]; int flags; };

/* FUN_0018de80 0x18DE80, 80 bytes */
int FUN_0018de80(struct Mem18de2 *a)
{
    int f = a->flags;
    if (f & 0xc00) {
        f = ((Mem18de *)g_sides[(unsigned)(f & 0xc) >> 2].w64[2])->p10->flags;
    }
    return f;
}
