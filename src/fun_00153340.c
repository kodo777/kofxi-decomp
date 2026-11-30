#include "symbols.h"

/* stage_getScriptSection 0x153340, 48 bytes */
/* desc: Returns a pointer to section idx of the stage's object script table block through its u16 offset table, or 0 if not
 * loaded. */
char *stage_getScriptSection(unsigned char idx)
{
    char *base = g_92ef80;
    return base ? base + *(unsigned short *)(base + idx * 2) : 0;
}
