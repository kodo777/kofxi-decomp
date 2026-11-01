#include "symbols.h"

/* FUN_0032a010 0x32A010, 32 bytes */
typedef struct {
    int w0;
    int w4;
    short s8;
    short sa;
} Obj32a010;

extern void FUN_00329ff0(Obj32a010 *p);

void FUN_0032a010(Obj32a010 *p)
{
    p->w0 = 0;
    p->w4 = 0;
    p->s8 = 0;
    p->sa = 0;
    FUN_00329ff0(p);
}
