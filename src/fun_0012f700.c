#include "symbols.h"

typedef struct { int a, b, c; } Ent12f700;
extern unsigned short g_415500;
extern Ent12f700 g_415200[64];

/* gfx_setKeyedTableEntry 0x12F700, 240 bytes */
/* desc: Updates the value for a two-int key in the table cleared by gfx_resetKeyedTable, appending a new entry if the key is
 * absent. */
int gfx_setKeyedTableEntry(int a, int b, int c)
{
    int i;
    int n = g_415500;
    if (n == 64) return -1;
    for (i = 0; i < n; i++) {
        if (g_415200[i].a == a && g_415200[i].b == b) {
            int t = g_415200[i].c;
            if (t == c) return -1;
            g_415200[i].c = c;
            return -1;
        }
    }
    g_415200[n].a = a;
    g_415200[n].b = b;
    g_415200[n].c = c;
    g_415500++;
    return 0;
}
