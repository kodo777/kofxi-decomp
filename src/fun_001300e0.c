#include "symbols.h"

extern unsigned char g_4155c8;
extern void side_setReady(void);

/* scene_AttractRankingLoop 0x1300E0, 80 bytes */
/* desc: handler set by scene_AttractRanking; waits for the done flag then changes to the exit handler */
void scene_AttractRankingLoop(int a)
{
    if (g_4155c8 != 0) {
        side_setReady();
        scene_change(scene_AttractRankingExit, a);
    }
}
