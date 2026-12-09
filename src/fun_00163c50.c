#include "symbols.h"

/* desc: Zeroes the two BSS work buffers g_9b4540 (194 bytes) and g_9b4610 (386 bytes) at game init, scene-system release and
 * reset-to-title. */
void sys_clearSceneWorkBuffers(void)
{
    FUN_00163c80();
    FUN_00163ce0();
}
