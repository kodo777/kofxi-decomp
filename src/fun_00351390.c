#include "symbols.h"

extern char s_405490[];
extern unsigned char D_009BDB79[];
extern unsigned char D_009BDB7A[];
extern void FUN_00350dc0(void);
extern void FUN_0010f948(char *s);
extern int FUN_002ed460(unsigned char *p, int n);

/* FUN_00351390 0x351390, 144 bytes */
int FUN_00351390(void)
{
    unsigned char buf[4];
    int i;

    FUN_00350dc0();
    i = g_9e9490 * 0x248;
    buf[0] = g_9bdb78[i];
    buf[1] = D_009BDB79[i];
    buf[2] = D_009BDB7A[i];
    FUN_0010f948(s_405490);
    return FUN_002ed460(buf, 4) != 0;
}
