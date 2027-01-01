#include "symbols.h"
/* 0x1A0560 */
extern void actor_drawSpriteLayers(int *p);

extern int fptodp(float f);                /* 0x1224C0 */
extern void gfx_setDarkenLevelStub(int a);            /* 0x19F500 */
extern void FUN_001a0560(void);            /* 0x12FFF0 */

/* actor_flushDrawQueue 0x1739C0, 256 bytes */
/* desc: Draws every queued actor, then empties the queue and resets the depth counters. */
void actor_flushDrawQueue(void)
{
    unsigned int i = 0;
    int *obj;
    int *p;
    if (g_9b6dc0 != 0) {
      p = g_9b6bc0;
      do {
        obj = (int *)*p;
        if (obj[0xdc / 4] == 0) {
            FUN_001a0560();
        }
        if (g_9bd9c8 & 1) {
            gfx_setDarkenLevelStub(fptodp(*(float *)&g_9bd9c0));
            gfx_beginDarkenStub();
        }
        actor_drawSpriteLayers(obj);
        if (g_9bd9c8 & 2) {
            gfx_endDarkenStub();
        }
        i++;
        p++;
      } while (i < (unsigned int)g_9b6dc0);
    }
    g_9b9df8 = g_9b9e00;
    g_9b6dc8 = 0;
    g_9b6dc0 = 0;
    actor_resetDrawQueueCount();
}
