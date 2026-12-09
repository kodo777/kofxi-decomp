#include "symbols.h"
extern void FUN_001a3130(int);

extern unsigned char g_35e078;
extern unsigned char g_9e9778;

/* sys_softReset 0x1A1BF0, 128 bytes */
/* desc: tears down and reinitialises subsystems and globals when the main loop requests a reset */
void sys_softReset(void)
{
    sys_softResetStub();
    sys_waitDiscReady();
    FUN_00206490();
    sys_resetGameGlobals();
    FUN_001a3130(0);
    FUN_001a3130(1);
    pool_resetSlots9eb900();
    file_resetSceneResources();
    sys_resetToTitle();
    slots_resetGlobals();
    slots_releaseAll();
    g_35e078 = 0xFF;
    g_9e9778 = 0;
}
