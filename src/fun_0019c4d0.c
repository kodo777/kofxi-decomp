#include "symbols.h"

/* spriteop_setScriptFloat 0x19C4D0, 32 bytes */
/* desc: Stores a float argument into global g_9bd580 on behalf of the sprite-op start-script task. */
void spriteop_setScriptFloat(float f)
{
    g_9bd580 = f;
}

void FUN_0019c4e0(void)
{
}
