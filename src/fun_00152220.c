#include "symbols.h"

extern char s_3dd100[];
void FUN_001a0560(void);
void debug_printfStub(int a0, const char *a1, ...);

/* fun_00152220 0x152220, 112 bytes */
/* desc: Appends an object to the stage object draw list, reporting a buffer overflow past 64 entries. */
void stage_queueObject(int a0)
{
    if (g_92f0f8 < 64) {
        g_92eff0[g_92f0f8++] = a0;
    } else {
        debug_printfStub(0x5000F, s_3dd100);
        FUN_001a0560();
    }
}
