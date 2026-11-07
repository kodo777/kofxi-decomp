#include "symbols.h"

extern signed char g_9ba218;
extern int g_9bb698;
extern signed char FUN_0014e350(void);
extern signed char FUN_00178460(void);
extern void FUN_0017a400(int a);
extern void FUN_0017a5d0(void);
extern void FUN_0019d740(int a);

/* FUN_0017b9c0 0x17B9C0, 224 bytes */
void FUN_0017b9c0(int a)
{
    if (g_9ba218 != 0 && FUN_0014e350() == 0) {
        if (g_9bb698 < 255) {
            g_9bb698 = g_9bb698 + 2;
        }
        FUN_0017a400(g_9bb698);
        return;
    }
    g_9bb698 = 0;
    g_9ba218 = 0;
    if (FUN_00178460() == 0) {
        FUN_0017a5d0();
    }
    if (FUN_00178460() == 5) {
        task_initPool();
        scene_change((SceneFn)FUN_0019d740, a);
    }
}
