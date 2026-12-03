#include "symbols.h"

/* actor_initColorEffectState 0x12E8F0, 48 bytes */
/* desc: Clears a small effect state record and stores its slot byte during actor and bullet work init. */
int actor_initColorEffectState(short *p, char c)
{
    *(char *)(p + 6) = c;
    p[3] = 0;
    p[4] = 0;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *((char *)p + 13) = 0;
    *((char *)p + 14) = 0;
    p[5] = 0;
    return 1;
}
