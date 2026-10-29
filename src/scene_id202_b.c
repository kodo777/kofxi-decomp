#include "symbols.h"

extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void FUN_001a0910(void);
extern void FUN_001a0430(void);
extern void FUN_0033a5f0(void);
extern void FUN_001a0b80(int);
extern void FUN_00306fe0(void);
extern void FUN_001a1c70(void);
extern void FUN_0031e7f0(int, int, int);
extern int  FUN_002fd280(void);
extern void FUN_002ff690(void);
extern void FUN_00358030(void);
extern void FUN_003540b0(void);
extern unsigned short g_9e9718;

/* scene_MainMenu_B 0x306EC0, 288 bytes */
void scene_MainMenu_B(void)
{
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0910();
    FUN_001a0430();
    FUN_0033a5f0();
    g_9bdae0 |= 2;
    g_9bda58[0] = 0;
    g_9bda58[1] = 0;
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0b80(0);
    FUN_001a0b80(1);
    setSceneId(0x202);
    FUN_00306fe0();
    FUN_001a1c70();
    FUN_0031e7f0(0, 0, 0);
    g_gameMode = GM_CHALLENGE;
    if (g_9e9718) {
        FUN_00156380((int)FUN_00358030);
    } else if (FUN_002fd280()) {
        FUN_00156350((int)FUN_002ff690, (SceneFn)FUN_003540b0);
    } else {
        FUN_00156380((int)FUN_003540b0);
    }
}
