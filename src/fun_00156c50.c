#include "symbols.h"

extern signed char g_9b4070[];

/* fx_opWaitTimerByMode 0x156C50, 208 bytes */
/* desc: script op: mode-dependent wait on the +0x266 timer (default 180), checking pause bits and the dim counter */
int fx_opWaitTimerByMode(unsigned char *a, char *b)
{
    unsigned int t;

    switch (*a) {
    case 0:
        break;
    case 1:
        if (*(unsigned int *)(b + 624) & 0x49200) {
            return 128;
        }
        if (g_9b4070[(*(unsigned int *)(b + 220) & 0xc) >> 2] == 0) {
            return 2;
        }
        break;
    case 2:
        if (*(unsigned int *)(b + 624) & 0x49200) {
            return 128;
        }
        break;
    default:
        break;
    }
    t = *(unsigned short *)(b + 614);
    if (t != 0) {
        t = t - 1;
        *(unsigned short *)(b + 614) = t;
        if ((short)t <= 0) {
            return 2;
        }
    } else {
        *(unsigned short *)(b + 614) = 180;
    }
    return 128;
}
