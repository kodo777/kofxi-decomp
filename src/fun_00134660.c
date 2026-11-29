#include "symbols.h"

/* menu_saveLeaderDoneFlags 0x134660, 96 bytes */
/* desc: copies bit 2 of each side's b50 flags into g_4158a0 at leader select init */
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
