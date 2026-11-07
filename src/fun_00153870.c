#include "symbols.h"

extern void FUN_0032c8e0(int);
extern void FUN_0018f2b0(int);
extern void FUN_0019f300(char *s);
extern void FUN_00309730(void);

/* FUN_00153870 0x153870, 192 bytes */
void FUN_00153870(void)
{
    unsigned int i;
    int *p;

    FUN_0032c8e0(4);
    p = g_92ef90;
    i = 0;
    do {
        i += 1;
        *p = 0;
        p += 1;
    } while (i < 4);
    g_92ef68 = 0;
    g_92ef60 = 0;
    g_92ef70 = 0;
    g_92ef88 = 0;
    g_92ef80 = 0;
    g_92ef78 = 0;
    FUN_0018f2b0(2);
    FUN_0019f300(s_35e7b8);
    FUN_0019f300(s_35e7c0);
    if (g_1d31e50 != 0) {
        pool_freeBlockCoalesce(g_1d31e50);
    }
    g_1d31e50 = 0;
    FUN_00309730();
}
