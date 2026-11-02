#include "symbols.h"

/* FUN_00204440 0x204440, 64 bytes */
extern char s_39a040[];
extern char s_399e84[];
extern void FUN_00204480(int a0, int a1, char *a2);

void FUN_00204440(void)
{
    FUN_00204480(320, 304, s_39a040);
    FUN_00204480(480, 372, s_399e84);
}
