#include "symbols.h"

extern void FUN_0010f948(char *s);
extern void FUN_002099d0(void (*fn)(void));
extern char s_4052f0[];
extern void FUN_003504b0(void);

/* FUN_00350470 0x350470, 64 bytes */
void FUN_00350470(void)
{
    FUN_0010f948(s_4052f0);
    g_9e9478 = 0x10000;
    FUN_002099d0(FUN_003504b0);
}
