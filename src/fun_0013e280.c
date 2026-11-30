#include "symbols.h"

extern unsigned char *com_getDecisionTable(int a, int b);
extern float rand_unitFloat(void);

/* com_pickWeightedChoice 0x13E280, 192 bytes */
/* desc: Picks one of n choices by weighted random from an AI data table row for the current AI level. */
int com_pickWeightedChoice(int a, int n)
{
    unsigned char *p;
    int sum, t, i;

    p = com_getDecisionTable(255, a);
    if (p == 0) {
        return 0;
    }
    p += g_415cc0 * n;
    t = (int)(256.0f * rand_unitFloat());
    sum = 0;
    i = 0;
    if (n > 0) {
        do {
            sum += *p;
            if (sum >= t) {
                break;
            }
            i++;
            p++;
        } while (i < n);
    }
    if (i >= n) {
        i = n - 1;
    }
    return i;
}
