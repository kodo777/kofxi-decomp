#include "symbols.h"

typedef struct { int a, b, c; } Ent12f670;
extern short g_415500;
extern Ent12f670 g_415200[64];

/* gfx_resetKeyedTable 0x12F670, 144 bytes */
/* desc: Clears the count and all 64 three-int entries of the keyed table that gfx_setKeyedTableEntry adds to. */
void gfx_resetKeyedTable(void)
{
    int i;
    g_415500 = 0;
    for (i = 0; i < 64; i++) {
        g_415200[i].a = 0;
        g_415200[i].b = 0;
        g_415200[i].c = 0;
    }
}
