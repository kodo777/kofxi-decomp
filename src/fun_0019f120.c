#include "symbols.h"
extern int FUN_00128ef8(void);
float rand_unitFloat(void);
void rand_fillFloatTable(void);
float rand_nextTableFloat(void);
float rand_gameUnitFloat(void);

/* rand_unitFloat 0x19F120, 96 bytes */
float rand_unitFloat(void)
{
    return (float)(FUN_00128ef8() % 1000000) / 1000000.0;
}
/* fun_0019f180 0x19F180, 96 bytes */
void rand_fillFloatTable(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        g_9bd5a0[i] = rand_unitFloat();
    }
    g_9bd588 = 0;
}
/* rand_nextTableFloat 0x19F1E0, 80 bytes */
/* desc: Returns the next float from a 256-entry table, wrapping the index at 255 back to 0. */
float rand_nextTableFloat(void)
{
    int i;
    if (g_9bd588 == 255) {
        g_9bd588 = 0;
    }
    i = g_9bd588;
    g_9bd588 = i + 1;
    return g_9bd5a0[i];
}
/* rand_gameUnitFloat 0x19F230, 64 bytes */
/* desc: Draws a random float, from the precomputed table in game mode 13 and from rand_unitFloat otherwise. */
float rand_gameUnitFloat(void)
{
    if (g_gameMode != GM_NETWORK_13) {
        return rand_unitFloat();
    } else {
        return rand_nextTableFloat();
    }
}
