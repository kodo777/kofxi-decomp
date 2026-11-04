#include "symbols.h"

extern int FUN_0018dd20(int idx);
extern float rand_unitFloat(void);

/* FUN_0013df70 0x13DF70, 160 bytes */
int FUN_0013df70(void)
{
    unsigned char *p;
    int sum;
    int i;
    int r;
    int base = FUN_0018dd20(7);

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
