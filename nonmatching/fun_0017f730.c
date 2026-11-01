/* NON-MATCHING best attempt: best 97.3%: only loop1 delay slot differs (ours nop, target fills with p++); reg names a4-a6 vs t0-t2 cosmetic. Tried array vs pointer walk, separate q, init/increment order, unsigned char return */
#include "symbols.h"

/* FUN_0017f730 0x17F730, 304 bytes */
unsigned char FUN_0017f730(int *obj)
{
    int found = 0;
    int **s;
    int **p;
    int **q;
    int i;
    int j;
    int k;

    if (obj == 0) {
        return 1;
    }
    s = (int **)((char *)g_sides + ((((unsigned)obj[0xDC / 4] & 0xC) >> 2) & 0xFF) * 0x248);
    p = s;
    for (i = 0; i < 3; p++, i++) {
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
        for (k = 0; k < (g_92f35b == 1 ? 8 : 16); s++, k++) {
            int *e = s[0x100 / 4];
            if (e != 0 && (int *)e[4] == obj) {
                found = 1;
                break;
            }
        }
    }
    return (found != 0) ^ 1;
}
