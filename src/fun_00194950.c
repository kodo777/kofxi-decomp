#include "symbols.h"

extern int g_9bd170;
extern int g_9bd178;
extern int g_9bd0f0;
extern int g_9bd0f8;
extern short FUN_001970f0(void);
extern short FUN_00197190(void);
extern short actor_checkBoxPairs(void);

/* actor_runQueuedHitChecks 0x194950, 400 bytes */
/* desc: Checks every queued actor against every queued actor of another side, then empties the queue. */
void actor_runQueuedHitChecks(void)
{
    unsigned short i = 0;
    unsigned short j = 0;
    short n;
    short m;

    if (*(unsigned short *)&g_9bd198 != 0) {
        for (n = *(unsigned short *)&g_9bd198; n > 0; n--) {
            g_9bd178 = g_9bd1a0[i * 2];
            g_9bd170 = g_9bd1a0[i * 2 + 1];
            i++;
            if (FUN_001970f0() != -1) {
                for (m = g_9bd198; m > 0; m--) {
                    g_9bd0f8 = g_9bd1a0[j * 2];
                    g_9bd0f0 = g_9bd1a0[j * 2 + 1];
                    j++;
                    if (FUN_00197190() != -1 && (g_9bd170 & 0xC) != (g_9bd0f0 & 0xC)) {
                        if (actor_checkBoxPairs() == -1) break;
                    }
                }
                j = 0;
            }
        }
        g_9bd198 = 0;
    }
    FUN_00197bd0();
}
