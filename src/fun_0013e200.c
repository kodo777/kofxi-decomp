#include "symbols.h"

extern unsigned char *FUN_0018dcc0(int a, int b);
extern float rand_unitFloat(void);

/* com_rollDecision 0x13E200, 128 bytes */
/* desc: Random yes/no check against the probability byte for a decision category at the current AI level. */
int com_rollDecision(unsigned char *a)
{
    unsigned char *p = FUN_0018dcc0(255, 0);
    if (p == 0) {
        return 0;
    }
    p += (int)a + g_415cc0 * 9;
    return (int)*p >= (int)(256.0f * rand_unitFloat());
}
