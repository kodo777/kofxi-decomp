#include "symbols.h"
#include "challenge.h"
#include "divcheck.h"
extern signed char g_9bd9f8;
extern int versus_getHandicapDamageLevel();

#define SCALE(a, v) \
    switch (v) { \
    case 0: a = (short)(a * 2); break; \
    case 1: d = a; d *= 1.5; a = (short)(unsigned int)d; break; \
    case 2: d = a; d *= 1.2; a = (short)(unsigned int)d; break; \
    case 3: break; \
    case 4: d = a; d *= 0.875; a = (short)(unsigned int)d; break; \
    case 5: d = a; d *= 0.75; a = (short)(unsigned int)d; break; \
    case 6: d = a; d *= 0.625; a = (short)(unsigned int)d; break; \
    case 7: a = (short)(a / 2); break; \
    }

/* actor_scaleDamage 0x19F780, 1440 bytes */
/* desc: Scales a negative health delta according to the game mode, damage option or handicap, keeping it at least one point of
 * damage. */
int actor_scaleDamage(int a, char b)
{
    int v;
    double d;
    unsigned char t;

    if ((short)a > 0) return a;
    t = g_gameMode;
    if (t == 6 || t == 14) {
        if (g_9bdb10 & (1 << (char)b)) return a;
        v = g_9bd9f8 / 16;
        if (v > 3) v = 3;
        SCALE(a, v);
        if ((short)a >= 0) a = -1;
        return a;
    } else if (t == 7) {
        if ((char)b == (g_9e9720 ^ 1)) {
            if ((*(int *)&g_challenge.w20) > 0) a = (short)(a / (short)(*(int *)&g_challenge.w20));
        }
        return a;
    } else if (t == 13) {
        v = versus_getHandicapDamageLevel((char)b);
        SCALE(a, v);
        if ((short)a >= 0) a = -1;
        return a;
    } else {
        if ((g_9e9478 & 0xff000000) || (unsigned)(t - 6) < 3) return a;
        if ((g_sceneId & 0xff00) == 0x100) return a;
        v = ((unsigned char *)&g_gameOpts.o5)[(char)b];
        SCALE(a, v);
        if ((short)a >= 0) a = -1;
        return a;
    }
}
