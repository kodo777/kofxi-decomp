#include "symbols.h"

/* com_getScriptOpGroup 0x13D4C0, 80 bytes */
/* desc: Returns the index of the opcode range in g_comOpGroupLast that contains a script byte. */
int com_getScriptOpGroup(int a)
{
    int i;
    int v = a & 0xff;

    for (i = 0; i < 20; i++) {
        if (v > g_comOpGroupLast[i] || v < 0) continue;
        break;
    }
    if (i == 20) i = 19;
    return i;
}
