#include "symbols.h"

/* actor_isTaskRefStale 0x17F730, 304 bytes */
/* desc: Returns 1 if the pointer is null or no longer matches any of its side's member or extra tasks. */
unsigned char actor_isTaskRefStale(int *obj)
{
    int found = 0;
    unsigned char side;
    int **s;
    int **p;
    int **q;
    int i;
    int j;
    int k;

    if (obj == 0) {
        return 1;
    }
    side = ((unsigned)obj[0xDC / 4] & 0xC) >> 2;
    s = (int **)((char *)g_sides + side * 0x248);
    for (i = 0, p = s; i < 3; i++, p++) {
        int *e = p[0x78 / 4];
        if (e != 0 && (int *)e[4] == obj) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        for (j = 0, q = s; j < 6; j++, q++) {
            int *e = q[0xA8 / 4];
            if (e != 0 && (int *)e[4] == obj) {
                found = 1;
                break;
            }
        }
    }
    if (found == 0) {
        for (k = 0; k < (g_settings.arcadeMode == 1 ? 8 : 16); s++, k++) {
            int *e = s[0x100 / 4];
            if (e != 0 && (int *)e[4] == obj) {
                found = 1;
                break;
            }
        }
    }
    return (found != 0) ^ 1;
}
