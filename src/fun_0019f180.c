#include "symbols.h"

extern float rand_unitFloat(void);

/* fun_0019f180 0x19F180, 96 bytes */
void rand_fillFloatTable(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        g_9bd5a0[i] = rand_unitFloat();
    }
    g_9bd588 = 0;
}
