#include "symbols.h"
#include "menuctx.h"

extern void FUN_00204120(void);
extern void FUN_00206df0(char *p);

/* FUN_002076c0 0x2076C0, 48 bytes */
void FUN_002076c0(void)
{
    FUN_00204120();
    FUN_00206df0((char *)&g_1c09bf8->in);
}
