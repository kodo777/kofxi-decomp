#include "symbols.h"
extern unsigned short pad_getSlotInput(int a, int b);

/* side_directorResultWait 0x17E540, 400 bytes */
/* desc: Side director phase that watches for a button press or both sides finishing and then sets the skip/done flag. */
void side_directorResultWait(int *arg0)
{
    int i;
    unsigned char n;
    unsigned char *p;
    unsigned short r;
    int s;
    int off;
    int t;
    unsigned short h;

    n = 0;
    i = 0;
    r = 0;

    do {
        if (g_9bdb10 & (1 << i)) n++;
        i++;
    } while (i < 4);
    p = *(unsigned char **)((char *)arg0 + 0x10);
    s = p[0];
    off = s * 0x248;
    t = *(int *)(*(int *)((char *)&g_sides[0].w64[0] + off) + 0x10);
    if (n > 1) {
        if (!(*(unsigned char *)(t + 0x4f0) & 0x80)) {
            r = pad_getSlotInput(actor_getPadSlot(s), 2);
        }
    } else {
        r = pad_getSlotInput(actor_getPadSlot(s), 2);
    }
    side_collectMemberStateRequests(p);
    if (r & 0x1f00) g_1d4d918 |= 0x40;
    h = *(unsigned short *)((char *)&g_sides[0].h12 + off);
    if ((h & 1) || (h & 2)) ((unsigned char *)&g_9bb838)[s] = 0xff;
    if (g_9bb838 == 0xffff) g_1d4d918 |= 0x40;
}
