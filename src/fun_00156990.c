#include "symbols.h"

typedef struct FadeEnt {
    unsigned char mode;
    char pad[35];
} FadeEnt;

typedef struct Obj {
    char pad0[0xdc];
    unsigned int fDC;
    char pad1[0x266 - 0xe0];
    short f266;
} Obj;

extern FadeEnt g_9b4080[];
extern signed char g_9b4070[];

/* fx_opBeginScreenDim 0x156990, 256 bytes */
/* desc: script op: sets the black/white/red fade colour, flags all actors and raises the per-side counter */
int fx_opBeginScreenDim(unsigned char *p, Obj *o)
{
    unsigned char m = *p;
    g_9b4080[(o->fDC & 0xc) >> 2].mode = m;
    switch (m) {
    case 2:
        gfx_setFadeColors(0xffff0000, 0xffff0000, 0xffff0000, g_9b4080);
        break;
    case 1:
        gfx_setFadeColors(-1, -1, -1, g_9b4080);
        o->f266 = 4;
        break;
    default:
        g_9b4080[(o->fDC & 0xc) >> 2].mode = 0;
        gfx_setFadeColors(0xff000000, 0xff000000, 0xff000000, g_9b4080);
        break;
    }
    stage_setEnabled(0);
    side_setActorsFlag100(0);
    g_9b4070[(o->fDC & 0xc) >> 2]++;
    return 2;
}
