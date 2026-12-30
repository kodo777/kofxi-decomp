#include "symbols.h"

extern int g_9bda38;
extern int g_9bda40;
extern unsigned char g_9bda50;
extern void side_applyPendingTaskStates(int);
extern void scene_GamePlayDrawModeInfo(int);
extern unsigned char *side_getPointActorByIndex(int);

/* scene_GamePlayFinishPoseLoop 0x3101B0, 560 bytes */
/* desc: After the round is decided, sets the winner and loser states and waits before the next round-end state. */
void scene_GamePlayFinishPoseLoop(int arg)
{
    unsigned char *o;
    int t;

    scene_GamePlayDrawModeInfo(arg);
    gfx_resetDepthCounters();
    side_applyPendingTaskStates(arg);
    if (g_sceneId == 0x102) {
        if (--g_9bda38 <= 0) {
            scene_change(scene_GamePlayRoundEndWaitLoop, arg);
            return;
        }
    }
    if (g_1d4d918 & 0x200) {
        if (g_1d4d918 & 0x10000) {
            g_sides[0].member[g_sides[0].b03].m18 = 5;
            g_sides[1].member[g_sides[1].b03].m18 = 5;
        } else {
            switch (g_9bda50) {
            case 0:
                g_sides[0].member[g_sides[0].b03].m18 = 1;
                o = side_getPointActorByIndex(1);
                if (o) {
                    o[0x8c] &= 3;
                    o[0x8c] |= 0x3c;
                }
                break;
            case 1:
                g_sides[1].member[g_sides[1].b03].m18 = 1;
                o = side_getPointActorByIndex(0);
                if (o) {
                    o[0x8c] &= 3;
                    o[0x8c] |= 0x3c;
                }
                break;
            case 2:
            case 3:
            default:
                g_sides[0].member[g_sides[0].b03].m18 = 5;
                g_sides[1].member[g_sides[1].b03].m18 = 5;
                break;
            }
        }
    }
    t = g_9bda40 - 1;
    g_9bda40 = t;
    if ((g_1d4d918 & 0x18) || t <= 0) {
        g_9bda40 = 900;
        practice_clearInputPlayFlags();
        scene_change(scene_GamePlayRoundEndWaitLoop, arg);
    }
}
