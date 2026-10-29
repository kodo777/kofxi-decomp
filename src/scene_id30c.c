#include "symbols.h"

extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_001a0d40(void);
extern void FUN_0031e7f0(int, int, int);
extern void FUN_0017c0a0(void);
extern void FUN_0019d740(int);
extern void FUN_0017bfa0(int);

/* scene_NameEntry 0x17BF20, 128 bytes */
void scene_NameEntry(int p)
{
    setSceneId(0x30C);
    FUN_001a0d40();
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_0031e7f0(0, 0, 0);
    scene_setNext(FUN_0019d740);
    FUN_0017c0a0();
    scene_change(FUN_0017bfa0, p);
}
