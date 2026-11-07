#include "symbols.h"

extern signed char g_9ba218;
extern int g_9bb6a0;
extern signed char FUN_0014e350(void);
extern signed char FUN_00178460(void);
extern void FUN_0017a3d0(int a);
extern void FUN_0017a5d0(void);
extern void FUN_00155dc0(int a);

/* FUN_0017be50 0x17BE50, 208 bytes */
void FUN_0017be50(int a)
{
    if (g_9ba218 != 0 && FUN_0014e350() == 0) {
        if (g_9bb6a0 < 255) {
            g_9bb6a0 = g_9bb6a0 + 2;
        }
        FUN_0017a3d0(g_9bb6a0);
        return;
    }
    g_9bb6a0 = 0;
    g_9ba218 = 0;
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        FUN_00155dc0(a);
    }
}
