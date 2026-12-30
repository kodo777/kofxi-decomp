#include "symbols.h"

extern unsigned int g_9ba1f8;
extern unsigned char g_9bd9f8;
extern unsigned char g_9bd9e8;
extern unsigned char g_9bd9d8;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f0;
extern unsigned char g_9bd9e0;
extern unsigned short g_92f350;
extern unsigned short g_9bdab0_dummy;

/* scene_resetAttractState 0x1548D0, 224 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Clears the game progress globals, the scene id, the ranking pages and record ranks, then applies the continue limit and
 * resets all sides. */
void scene_resetAttractState(void)
{
    int i;

    g_9ba1f8 = 0;
    g_9bdaa0 = 2;
    g_9bdb10 = 0;
    g_9bd9f8 = 0;
    g_9bdb00 = 0;
    g_9bd9e8 = 0;
    g_sceneId = 0;
    g_9bd9d8 = 0;
    g_9bda08 = 0;
    i = 0xFF;
    g_9bd9f0 = 0;
    g_9bd9e0 = 0;
    g_92f350 = 0;
    g_9bb828[0] = i;
    g_9bb820[0] = i;
    g_9bb828[1] = i;
    g_9bb820[1] = i;
    g_9bb828[2] = i;
    g_9bb820[2] = i;
    g_9bb828[3] = i;
    g_9bb820[3] = i;
    scene_setRankingPages(0, 0);
    side_applyContinueLimit();
    side_resetAll();
}
#pragma pop
