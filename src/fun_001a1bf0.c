#include "symbols.h"

extern unsigned char g_35e078;
extern unsigned char g_9e9778;
extern void FUN_0019f770(void);
extern void FUN_001a4330(void);
extern void FUN_00206490(void);
extern void FUN_001a1c70(void);
extern void FUN_001a3130(int);
extern void FUN_0031f300(void);

/* FUN_001a1bf0 0x1A1BF0, 128 bytes */
void FUN_001a1bf0(void)
{
    FUN_0019f770();
    FUN_001a4330();
    FUN_00206490();
    FUN_001a1c70();
    FUN_001a3130(0);
    FUN_001a3130(1);
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_0031f300();
    slots_resetGlobals();
    slots_releaseAll();
    g_35e078 = 0xFF;
    g_9e9778 = 0;
}
