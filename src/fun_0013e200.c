#include "symbols.h"

extern unsigned char *FUN_0018dcc0(int a, int b);
extern float rand_unitFloat(void);

/* FUN_0013e200 0x13E200, 128 bytes */
int FUN_0013e200(unsigned char *a)
{
    unsigned char *p = FUN_0018dcc0(255, 0);
    if (p == 0) {
        return 0;
    }
    p += (int)a + g_415cc0 * 9;
    return (int)*p >= (int)(256.0f * rand_unitFloat());
}
