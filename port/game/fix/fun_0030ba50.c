/* port: sceVu0CopyVector (0x30BA50): lq/sq of one quadword. */
#include "symbols.h"
void sceVu0CopyVector(float *v0, float *v1)
{
    *(__int128 *)v0 = *(__int128 *)v1;
}
