#include "include_asm.h"
#include "symbols.h"

int scene_setNext(SceneFn fn)
{
    g_92f78c = fn;
    return 1;
}

void FUN_00156350(int a, SceneFn b)
{
    FUN_00156380(a);
    scene_setNext(b);
}

int FUN_00156380(int v)
{
    g_92f788 = v;
    return 1;
}
