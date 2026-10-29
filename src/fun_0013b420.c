#include "symbols.h"

extern unsigned char g_415bf0;
void FUN_0013b290(void);
unsigned char FUN_0013b360(void);
void FUN_00137130(int a, int b);

/* FUN_0013b420 0x13B420, 64 bytes */
void FUN_0013b420(int a)
{
    g_415bf0 = 0;
    FUN_0013b290();
    FUN_00137130(a, FUN_0013b360());
}
