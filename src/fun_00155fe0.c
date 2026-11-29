#include "symbols.h"

/* scene_runCurrent 0x155FE0, 32 bytes */
/* desc: calls the current scene function with the scene context, once per frame */
void scene_runCurrent(void)
{
    ((void (*)(char *))g_92f788)(g_92f780);
}
