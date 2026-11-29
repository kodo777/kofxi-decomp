#include "symbols.h"

/* scene_GamePlayRecordMembers 0x310630, 176 bytes */
/* desc: Outside the demo and challenge modes, sets per-character flags for each member of a side. */
void scene_GamePlayRecordMembers(int arg0)
{
    unsigned char *p;
    unsigned char *q;
    int i;

    if (g_sceneId == 0x102) return;
    if (g_gameMode == 7) return;
    i = 0;
    if (g_sides[arg0].b05 > 0) {
        p = (unsigned char *)g_sides + arg0 * 0x248;
        q = p + 5;
        do {
            unlock_queueForChara(p[0x14d]);
            i++;
            p += 0x20;
        } while (i < *q);
    }
}
