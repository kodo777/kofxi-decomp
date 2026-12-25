#include "symbols.h"

extern void *FUN_00127120(void *d, const void *s, int n);
extern char g_405200[];
void FUN_0034d650(void);

/* FUN_0034d5e0 0x34D5E0, 108 bytes: sends request 0x3010 with the 32-byte name and a string */
void FUN_0034d5e0(void)
{
    struct { char name[32]; char s[8]; } s;
    FUN_001272d8(&s, 0, 40);
    FUN_00127120(s.name, g_1dedda0, 32);
    FUN_00129f70(s.s, g_405200);
    FUN_0020fe58(g_1ddeab8, 0x3010, &s, 40);
    net_setAwaitReplyNext((void *)FUN_0034d650);
}
