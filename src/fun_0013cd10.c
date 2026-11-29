#include "symbols.h"
extern int FUN_0013d510(int a, int i);
extern void (*g_35dd10[])(int, int, int);

/* com_checkScriptOpDone 0x13CD10, 112 bytes */
/* desc: Calls the completion handler for the class of the current script opcode, whose result decides whether the script advances. */
void com_checkScriptOpDone(int a, int b)
{
    int i = FUN_0013d4c0(a);
    g_35dd10[i](i, FUN_0013d510(a, i), b);
}
