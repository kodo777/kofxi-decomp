#include "symbols.h"

extern void FUN_00177f70(void);
extern void FUN_00176330(int);
extern void FUN_00176540(int);

void FUN_00176430(int *p)
{
    int v = p[4];
    FUN_00177f70();
    FUN_00176330(v);
    scene_change(FUN_00176540, (int)p);
}
