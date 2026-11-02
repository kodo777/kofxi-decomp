#include "symbols.h"

extern void FUN_00350dc0(void);
extern int FUN_002ed460(unsigned char *p, int n);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_003519c0(void);
extern unsigned char g_9e94a0;  /* 0x9E94A0 */

/* fun_00351970 0x351970, 80 bytes */
void FUN_00351970(void)
{
    unsigned char buf[4];

    FUN_00350dc0();
    buf[0] = g_9e94a0;
    if (FUN_002ed460(buf, 4) != 0) {
        FUN_002099d0(FUN_003519c0);
    }
}
