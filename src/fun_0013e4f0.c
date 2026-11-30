#include "symbols.h"

extern unsigned char *com_getDecisionTable(int a, int b);

/* com_getGuardDecisionTime 0x13E4F0, 80 bytes */
/* desc: Reads the guard decision timer length for the current AI level from the AI data table. */
unsigned char com_getGuardDecisionTime(void)
{
    unsigned char *p = com_getDecisionTable(255, 0);
    if (p == 0) {
        return 0;
    }
    {
        int off = g_415cc0 * 9 + 8;
        return *(unsigned char *)((int)p + off);
    }
}
