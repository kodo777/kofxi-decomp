#include "symbols.h"

/* menu_saveLeaderDoneFlags 0x134660, 96 bytes */
void menu_saveLeaderDoneFlags(void)
{
    int i;
    Side *p;
    unsigned char *q;

    i = 0;
    p = g_sides;
    q = g_4158a0;
    do {
        if (p->b50 & 2) {
            *q = 1;
        } else {
            *q = 0;
        }
        i++;
        p++;
        q++;
    } while (i < 4);
}
