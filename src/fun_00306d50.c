#include "symbols.h"

/* scene 0x202 init, variant A (FUN_00306d50, 256 bytes) */
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void FUN_001a0910(void);
extern void FUN_001a0430(void);
extern void FUN_0033a5f0(void);
extern void FUN_001a0b80(int);
extern void FUN_00305940(void);
extern void FUN_00339fd0(void);
extern void FUN_00306fe0(void);
extern void FUN_001a1c70(void);
extern void FUN_0031e7f0(int, int, int);
extern int  FUN_002fd280(void);
extern void FUN_002ff690(void);
extern void FUN_0032fc40();

void FUN_00306d50(void)
{
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0910();
    FUN_001a0430();
    FUN_0033a5f0();
    g_9bdae0 |= 2;
    g_9bda58 = 0;
    g_9bda59 = 0;
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_001a0b80(0);
    FUN_001a0b80(1);
    FUN_00305940();
    FUN_00339fd0();
    FUN_001a0910();
    setSceneId(0x202);
    FUN_00306fe0();
    FUN_001a1c70();
    FUN_0031e7f0(0, 0, 0);
    if (FUN_002fd280()) {
        FUN_00156350((int)FUN_002ff690, (SceneFn)FUN_0032fc40);
    } else {
        FUN_0032fc40();
    }
}
