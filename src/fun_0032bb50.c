#include "symbols.h"

/* obj_scriptOpSetRandomSpawnArea 0x32BB50, 128 bytes */
typedef struct { short a, b; unsigned short c, d, e; } In32bb50;
typedef struct { char pad[124]; float x; float y; } Sc32bb50;

/* desc: Script opcode that stores the scaled offset and random spread used by the random child spawn opcode. */
int obj_scriptOpSetRandomSpawnArea(In32bb50 *in, Sc32bb50 *sc)
{
    g_1dcf350 = (short)(in->a * sc->x);
    g_1dcf352 = (short)(in->b * sc->y);
    g_1dcf354 = in->c;
    g_1dcf356 = in->d;
    g_1dcf358 = in->e;
    return 5;
}
