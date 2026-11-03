/* NON-MATCHING best attempt: best 98.0%: only addu operand order differs (target b+a with a->x loaded first; ours a+b). Tried b->x+a->x (95.8%, b loaded first), temps short/int, += , casts, struct copy (21.9%). */
#include "symbols.h"

/* FUN_00328760 0x328760, 48 bytes */
typedef struct { short x, y; } V2;
typedef struct { char pad[12]; short x, y; } Obj;

int FUN_00328760(V2 *a, Obj *b)
{
    b->x = a->x + b->x;
    b->y = a->y + b->y;
    return 2;
}
