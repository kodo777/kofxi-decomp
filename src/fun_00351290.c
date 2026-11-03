#include "symbols.h"

extern void FUN_00350dc0(void);
extern void FUN_0010f948(char *s);
extern int FUN_002ed460(unsigned char *p, int n);
extern char s_405470[];
extern unsigned char g_9bdb51[];

/* fun_00351290 0x351290, 112 bytes */
int FUN_00351290(void)
{
    unsigned char buf[4];

    FUN_00350dc0();
    buf[0] = g_9bdb51[g_9e9490 * 584];
    FUN_0010f948(s_405470);
    return FUN_002ed460(buf, 4) != 0;
}
