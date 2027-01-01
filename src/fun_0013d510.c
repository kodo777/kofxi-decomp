#include "symbols.h"

extern int g_3dcb6c[];

/* com_getScriptOpIndex 0x13D510, 48 bytes */
/* desc: Converts a script byte to its offset within its opcode group. */
int com_getScriptOpIndex(a, i)   /* K&R-style definition: its callers declare (int, int) and pass the opcode unmasked */
    unsigned char a;
    int i;
{
    if (i > 0) {
        return a - (g_3dcb6c[i] + 1);
    }
    return a;
}
