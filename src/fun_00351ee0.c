#include "symbols.h"

extern int g_3d40a0;
extern int g_3d41e0;
extern void FUN_00224c60(int a, int b, int c);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00351f20(void);

/* FUN_00351ee0 0x351EE0, 64 bytes */
void FUN_00351ee0(void)
{
    FUN_00224c60(g_3d40a0, g_3d40a8, g_3d41e0);
    FUN_002099d0(FUN_00351f20);
}
