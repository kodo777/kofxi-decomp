#include "symbols.h"

/* statement order is the one that makes the scheduler emit the original store order (docs/MATCHING-TIPS.md) */
void setSceneId(unsigned short id)
{
    g_prevSceneId = g_sceneId;
    g_sceneId = id;
    g_9bd9d0 = 0;
}
