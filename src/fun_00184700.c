#include "symbols.h"

/* actor_resetFlagHandlers 0x184700, 176 bytes */
/* desc: Clears the actor's active flag mask and all 32 flag handler records. */
void actor_resetFlagHandlers(char *p)
{
    int i;
    *(int *)(p + 0xf8) = 0;
    p[0xfc] = 0;
    for (i = 0; i < 32; i += 8) {
        short *s = (short *)(p + 0x100);
        s[2] = 0;
        s[0] = 0;
        s[1] = 0;
        s[3] = 0;
        s[6] = 0;
        s[4] = 0;
        s[5] = 0;
        s[7] = 0;
        s[10] = 0;
        s[8] = 0;
        s[9] = 0;
        s[11] = 0;
        s[14] = 0;
        s[12] = 0;
        s[13] = 0;
        s[15] = 0;
        s[18] = 0;
        s[16] = 0;
        s[17] = 0;
        s[19] = 0;
        s[22] = 0;
        s[20] = 0;
        s[21] = 0;
        s[23] = 0;
        s[26] = 0;
        s[24] = 0;
        s[25] = 0;
        s[27] = 0;
        s[30] = 0;
        s[28] = 0;
        s[29] = 0;
        s[31] = 0;
        p += 64;
    }
}
