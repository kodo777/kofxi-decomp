#include "symbols.h"
extern float rand_unitFloat(void);

/* com_rollGroundScriptClass 0x13DF70, 160 bytes */
/* desc: Picks one of 8 classes by weighted random from the AI-level row of table 7, used by com_pickClassScript when the actor is not
 * airborne. */
int com_rollGroundScriptClass(void)
{
    unsigned char *p;
    int sum;
    int i;
    int r;
    int base = com_getCommonParamTable(7);

    if (base == 0) {
        return 0;
    }
    p = (unsigned char *)(base + g_415cc0 * 8);
    r = (int)(255.0f * rand_unitFloat());
    sum = 0;
    for (i = 0; i < 8; i++) {
        sum += *p;
        if (sum >= r) break;
        p++;
    }
    if (i >= 8) {
        i = 7;
    }
    return i;
}
