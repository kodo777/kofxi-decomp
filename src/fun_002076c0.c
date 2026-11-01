#include "symbols.h"

extern char *g_1c09bf8; /* 0x1C09BF8 */
extern void FUN_00204120(void);
extern void FUN_00206df0(char *p);

/* FUN_002076c0 0x2076C0, 48 bytes */
void FUN_002076c0(void)
{
    FUN_00204120();
    FUN_00206df0(g_1c09bf8 + 0x824);
}
