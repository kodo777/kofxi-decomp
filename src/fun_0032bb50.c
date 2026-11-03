#include "symbols.h"

/* FUN_0032bb50 0x32BB50, 128 bytes */
typedef struct { short a, b; unsigned short c, d, e; } In32bb50;
typedef struct { char pad[124]; float x; float y; } Sc32bb50;

int FUN_0032bb50(In32bb50 *in, Sc32bb50 *sc)
{
    g_1dcf350 = (short)(in->a * sc->x);
    g_1dcf352 = (short)(in->b * sc->y);
    g_1dcf354 = in->c;
    g_1dcf356 = in->d;
    g_1dcf358 = in->e;
    return 5;
}
