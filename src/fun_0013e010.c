#include "symbols.h"
extern float rand_unitFloat(void);

/* com_rollAirScriptClass 0x13E010, 160 bytes */
/* desc: Picks one of 3 classes by weighted random from the AI-level row of table 8, used by com_pickClassScript when the actor is
 * airborne. */
int com_rollAirScriptClass(void)
{
    unsigned char *p;
    int sum;
    int i;
    int t;
    int r = com_getCommonParamTable(8);

    if (r == 0) {
        return 0;
    }
    p = (unsigned char *)r + g_415cc0 * 3;
    t = (int)(255.0f * rand_unitFloat());
    sum = 0;
    i = 0;
    do {
        sum += *p;
        if (sum >= t) {
            break;
        }
        i++;
        p++;
    } while (i < 3);
    if (i >= 3) {
        i = 2;
    }
    return i;
}
