#include "symbols.h"
#include "scene.h"

#define SIDE(a) (((a)[0xdc / 4] & 0xc) >> 2)
#define SLOT(a) (((a)[0xdc / 4] & 0x30) >> 4)

/* actor_getChildContactFlags 0x1654d0, 224 bytes */
/* desc: Scans the side's object list for entries with the same side and slot and returns bits describing their contact flags. */
int actor_getChildContactFlags(unsigned int *arg)
{
    int r = 0;
    int i = 0;
    unsigned int s = SIDE(arg);
    unsigned int t = SLOT(arg);
    int *p = (int *)&g_sides[s];
    while (i < (g_settings.arcadeMode == 1 ? 8 : 16)) {
        int *o = (int *)p[0x100 / 4];
        if (o != 0 && (o = (int *)o[0x10 / 4], SIDE(arg) == s) && SLOT(arg) == t) {
            int f = o[0x494 / 4];
            if ((f & 0x80000) && (f & 0x20000))
                r |= 2;
            if (!(f & 0x80000) && (f & 0x20000))
                r |= 1;
        }
        p++;
        i++;
    }
    return r;
}
