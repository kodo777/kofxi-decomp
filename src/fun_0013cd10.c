#include "symbols.h"
extern int com_getScriptOpIndex();   /* K&R-style, as its definition (0x13D510) */
extern int (*g_comOpDone[])(int, int, int);

/* com_checkScriptOpDone 0x13CD10, 112 bytes */
/* desc: Calls the completion handler for the class of the current script opcode, whose result decides whether the script advances. */
int com_checkScriptOpDone(int a, int b)
{
    int i = com_getScriptOpGroup(a);
    return g_comOpDone[i](i, com_getScriptOpIndex(a, i), b);
}
