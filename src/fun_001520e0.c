#include "symbols.h"

extern void obj_animUpdate(void *p);
extern void FUN_00321c80(void *p, void *q, int r);
extern void fx_paramStep(void *p);
extern void FUN_00152150(void *p);
extern void FUN_00152220(void *p);

/* fun_001520e0 0x1520E0, 112 bytes */
void FUN_001520e0(char *p)
{
    if (!(g_92f348 & 2)) {
        obj_animUpdate(p);
        FUN_00321c80(p, p + 0x124, *(unsigned char *)(p + 0x78));
        fx_paramStep(p + 0x4c);
        *(float *)(p + 0x7c) = *(float *)(p + 0x4c);
        *(float *)(p + 0x80) = *(float *)(p + 0x50);
        FUN_00152150(p);
        FUN_00152220(p);
    }
}
