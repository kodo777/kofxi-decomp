#include "symbols.h"

/* stage_startShake 0x152840, 240 bytes */
/* desc: Starts a screen shake from one of three presets of rising vertical amplitude, lasting 20 frames. */
void stage_startShake(int arg0)
{
    g_92f348 |= 0x14;
    switch (arg0) {
    case 0:
        g_92efdf = 1;
        g_92efe2 = 0;
        g_92efe4 = 4;
        g_92efdd = 0x14;
        g_92efdc = 1;
        break;
    case 1:
        g_92efdf = 1;
        g_92efe2 = 0;
        g_92efe4 = 8;
        g_92efdd = 0x14;
        g_92efdc = 2;
        break;
    case 2:
        g_92efdf = 1;
        g_92efe2 = 0;
        g_92efe4 = 12;
        g_92efdd = 0x14;
        g_92efdc = 3;
        break;
    }
    g_92efe0 = 0;
    g_92efde = 0;
}
