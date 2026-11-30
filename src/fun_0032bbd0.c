#include "symbols.h"
extern float rand_gameUnitFloat(void);

/* obj_scriptOpSpawnChildRandom 0x32BBD0, 400 bytes */
typedef struct { unsigned short v[6]; } In32bbd0;
typedef struct { char pad[628]; unsigned char flags; } Sc32bbd0;

/* desc: Script opcode that creates a child scripted object from one of two random choices at a random position within the stored
 * spawn area. */
int obj_scriptOpSpawnChildRandom(In32bbd0 *in, Sc32bbd0 *sc, int f)
{
    if (sc->flags & 2) {
        int i;
        unsigned int x, y;
        unsigned short e[8];
        e[6] = in->v[0];
        e[4] = in->v[1];
        e[2] = in->v[2];
        e[7] = in->v[3];
        e[5] = in->v[4];
        e[3] = in->v[5];
        i = 2.0f * rand_gameUnitFloat();
        x = g_1dcf354;
        x = (int)(2.0f * (x * rand_gameUnitFloat())) - (unsigned short)x;
        y = g_1dcf356;
        y = (int)(2.0f * (y * rand_gameUnitFloat())) - (unsigned short)y;
        obj_createScriptTask(e[i + 6], e[i + 4], e[i + 2], (short)(g_1dcf350 + x), (short)(g_1dcf352 + y), f);
    }
    return 6;
}
