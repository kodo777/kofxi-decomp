#include "symbols.h"
extern int com_getScriptOpIndex(int a, int i);
extern void (*g_comOpDone[])(int, int, int);

/* com_checkScriptOpDone 0x13CD10, 112 bytes */
/* desc: Calls the completion handler for the class of the current script opcode, whose result decides whether the script advances. */
void com_checkScriptOpDone(int a, int b)
{
    int i = com_getScriptOpGroup(a);
    g_comOpDone[i](i, com_getScriptOpIndex(a, i), b);
}
