#include "symbols.h"

extern char s_35d840[];
extern int g_4159c0[];
extern int g_415608;
extern void FUN_0019f300(char *s);
extern void FUN_0032c8e0(int);
extern void FUN_0018f5a0(void);

/* FUN_00131c70 0x131C70, 96 bytes */
void FUN_00131c70(void)
{
    unsigned int i;
    int *p;

    FUN_0019f300(s_35d840);
    FUN_0032c8e0(1);
    p = g_4159c0;
    i = 0;
    do {
        i++;
        *p = 0;
        p++;
    } while (i < 54);
    g_415608 = 0;
    FUN_0018f5a0();
}
