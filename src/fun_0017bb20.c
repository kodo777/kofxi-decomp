#include "symbols.h"

/* scene 0x100 init (FUN_0017bb20, 176 bytes) */
extern void FUN_001717d0(void);
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_001a0c00(void);
extern void FUN_0031e7f0(int, int, int);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void FUN_0014bc30(int);
extern void FUN_00329670(int);
extern void FUN_0017bbd0(int);

void FUN_0017bb20(int p)
{
    FUN_001717d0();
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_001a0c00();
    FUN_0031e7f0(0, 0, 0);
    setSceneId(0x100);
    scene_setNext(FUN_00329670);
    FUN_001762f0();
    FUN_001768a0(p, 0);
    FUN_00178450();
    scene_change(FUN_0017bbd0, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
    FUN_0014bc30(0);
}
