#include "symbols.h"

extern int FUN_0018dd20(int idx);
extern float rand_unitFloat(void);

/* FUN_0013e010 0x13E010, 160 bytes */
int FUN_0013e010(void)
{
    unsigned char *p;
    int sum;
    int i;
    int t;
    int r = FUN_0018dd20(8);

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
