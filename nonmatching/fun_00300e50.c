/* NON-MATCHING best attempt: best 81.8%: only diff is scheduling in 2nd call: target has addiu a2 lo before jal with move a1,zero in delay slot; ours puts addiu a2 in delay slot. Tried early-return vs if/else, a1 as int/void* /long long/fnptr (callee a1 is a callback), local cb var (worse). */
#include "symbols.h"

extern int g_9e97b0;
extern void scene_MainMenu_D(void);
extern void FUN_002fe150(int a, void (*cb)(void));
extern void FUN_002fe270(int a, void (*b)(void), void (*cb)(void));

/* fun_00300e50 0x300E50, 96 bytes */
void FUN_00300e50(void)
{
    FUN_001a4610(2);
    if (g_9e97b0 == 0) {
        FUN_002fe150(0x1f, scene_MainMenu_D);
    } else {
        FUN_002fe270(0x17, 0, scene_MainMenu_D);
    }
}
