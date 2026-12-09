#include "symbols.h"
extern int com_getScriptOpIndex(int a, int i);
extern void (*g_comOpStart[])(int, void *);

/* com_startScriptOp 0x13CC90, 128 bytes */
/* desc: Counts down the op timer and calls the setup handler for the class of the current script opcode. */
void com_startScriptOp(int a, char *b)
{
    int i = com_getScriptOpGroup(a);
    int r = com_getScriptOpIndex(a, i);
    if (*(short *)(b + 0x20c) > 0) {
        *(short *)(b + 0x20c) = *(short *)(b + 0x20c) - 1;
    } else {
        *(short *)(b + 0x20c) = 0;
    }
    g_comOpStart[i](r, b);
}
