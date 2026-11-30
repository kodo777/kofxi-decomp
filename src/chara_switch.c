#include "symbols.h"

/* desc: Returns a small type code from the stage id and X position, used to choose a sound effect variant. */
int snd_getStageSurfaceType(short *p)
{
    int r;
    switch (g_stageId) {
    case 0: r = 0; break;
    case 1:
        if (*p >= 0 && *p < 0x422) r = 1; else r = 2;
        break;
    case 2: r = 0; break;
    case 3: r = 1; break;
    case 4:
        if (*p < 0x189) r = 3; else r = (*p < 0x506) ? 2 : 1;
        break;
    case 5: r = 0; break;
    case 6: r = 1; break;
    case 7: r = 0; break;
    case 8: r = 0; break;
    case 9:
    case 10: r = 2; break;
    default: r = 0;
    }
    return r;
}
