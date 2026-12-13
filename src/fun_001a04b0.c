#include "symbols.h"
extern void fptodp(float f);               /* 0x1224C0 */

/* sys_getFrameElapsedMs 0x1A04B0, 128 bytes */
/* desc: Converts the time elapsed since the frame start mark to milliseconds as a double. */
double sys_getFrameElapsedMs(void)
{
    return (float)time_ticksToMs(sys_getTimeDiff(g_9bda28, sys_getTimeMicros())) / 1000.0f;
}
