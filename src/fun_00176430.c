#include "symbols.h"
extern void result_setDataPointers(int);
extern void result_taskStartBankLoad(int);

void result_taskSetupData(int *p)
{
    int v = p[4];
    FUN_00177f70();
    result_setDataPointers(v);
    scene_change(result_taskStartBankLoad, (int)p);
}
