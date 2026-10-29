#include "symbols.h"

/* FUN_00134660 0x134660, 96 bytes */
void FUN_00134660(void)
{
    int i;
    unsigned char *p, *q;

    i = 0;
    p = g_9bdb50;
    q = g_4158a0;
    do {
        if (p[0x50] & 2) {
            *q = 1;
        } else {
            *q = 0;
        }
        i++;
        p += 0x248;
        q++;
    } while (i < 4);
}
