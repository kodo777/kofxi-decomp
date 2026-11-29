#include "include_asm.h"
#include "symbols.h"

int scene_setNext(SceneFn fn)
{
    g_92f78c = fn;
    return 1;
}

void scene_setCurrentAndNext(int a, SceneFn b)
{
    scene_setCurrent(a);
    scene_setNext(b);
}

int scene_setCurrent(int v)
{
    g_92f788 = v;
    return 1;
}
