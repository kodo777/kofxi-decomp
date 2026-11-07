#include "symbols.h"

extern unsigned char *FUN_0018dcc0(int a, int b);
extern float rand_unitFloat(void);

/* FUN_0013e280 0x13E280, 192 bytes */
int FUN_0013e280(int a, int n)
{
    unsigned char *p;
    int sum, t, i;

    p = FUN_0018dcc0(255, a);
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
