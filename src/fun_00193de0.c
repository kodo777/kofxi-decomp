#include "symbols.h"

extern unsigned char *FUN_00189fe0(int a);

/* FUN_00193de0 0x193DE0, 160 bytes */
int FUN_00193de0(int *a)
{
    int n;
    if (!(FUN_00189fe0(a[55])[0x4f0] & 0x80) && !(*(unsigned short *)((char *)a + 0x3a4) & 0x80) && (unsigned short)g_9bd198 < 64) {
        n = (unsigned short)g_9bd198;
        g_9bd1a0[n * 2] = (int)a;
        g_9bd1a4[n * 2] = a[55];
        g_9bd198 = n + 1;
        return 0;
    }
    return -1;
}
