#include "symbols.h"

/* FUN_00328760 0x328760, 48 bytes */
typedef struct { short x, y; } V2;
typedef struct { char pad[12]; short x, y; } Obj;

int FUN_00328760(V2 *a, Obj *b)
{
    { short t = a->x; t = b->x + t; b->x = t; }
    { short t = a->y; t = b->y + t; b->y = t; }
    return 2;
}
