#include "symbols.h"

extern char s_4053c0[];
extern void FUN_0010f948(char *);

/* FUN_00350d90 0x350D90, 48 bytes */
void FUN_00350d90(void)
{
    FUN_0010f948(s_4053c0);
    net_abortSession(9);
}
