#include "symbols.h"

extern float rand_unitFloat(void);

/* com_checkRandomCond 0x13EE70, 256 bytes */
/* desc: Script condition that rolls a random chance once and returns the remembered result afterwards. */
int com_checkRandomCond(int n, char *o)
{
    int r;
    int sh;
    if (*(int *)(o + 0x238) & 8) {
        return ((*(unsigned short *)(o + 0x234) & 4) != 0) ^ 1;
    }
    *(int *)(o + 0x238) |= 8;
    if (n < 4) {
        sh = 1 << (n + 1);
    } else {
        sh = 1 << (n - 2);
    }
    r = (int)((float)sh * rand_unitFloat());
    if (n < 4) {
        if (r == 0) {
            *(unsigned short *)(o + 0x234) &= 0xfffb;
            return 1;
        } else {
            *(unsigned short *)(o + 0x234) |= 4;
            return 0;
        }
    } else {
        if (r == 0) {
            *(unsigned short *)(o + 0x234) |= 4;
            return 0;
        } else {
            *(unsigned short *)(o + 0x234) &= 0xfffb;
            return 1;
        }
    }
}
