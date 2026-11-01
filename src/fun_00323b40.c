#include "symbols.h"

typedef struct { int a; char b; } S323b40;
extern S323b40 *FUN_00321f90(void);

/* FUN_00323b40 0x323B40, 48 bytes */
int FUN_00323b40(void)
{
    S323b40 *p = FUN_00321f90();
    return p->a ? p->b != 0 : 1;
}
