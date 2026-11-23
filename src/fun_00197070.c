#include "symbols.h"

extern unsigned short g_9bd160;
extern unsigned char g_9bd070;
extern int FUN_0018e020(unsigned short, unsigned char, int);

/* FUN_00197070 0x197070, 48 bytes */
void FUN_00197070(unsigned char *a)
{
    g_9bd070 = FUN_0018e020(g_9bd160, a[3], 0);
}
