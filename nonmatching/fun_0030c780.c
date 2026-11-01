/* NON-MATCHING best attempt: best 99.9%: only prologue load order/regs differ (idx should be a1, dst v1, tbl t1 loaded before src); tried local decl order, tbl local, n-first, n/idx reuse */
#include "symbols.h"

/* FUN_0030c780 0x30C780, 2864 bytes */
void FUN_0030c780(int *a)
{
    int *obj = (int *)a[8];
    if (((int *)obj[4])[0x158 / 4] != 0) {
        unsigned int i;
        unsigned int n;
        unsigned int *src;
        unsigned int *dst;
        float scale;
        int idx = obj[44];
        dst = (unsigned int *)(obj[46] + 16);
        src = (unsigned int *)a[11];
        n = a[9];
        scale = ((float *)a[12])[idx];
        for (i = 0; i < n; i++) {
            dst[3] = (unsigned int)(scale * src[0]);
            dst[15] = (unsigned int)(scale * src[1]);
            dst[27] = (unsigned int)(scale * src[2]);
            src += 3;
            dst += 36;
        }
    }
}
