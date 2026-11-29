#include "symbols.h"
#include "scene.h"
extern int FUN_002ed2f0(unsigned char *p, int n, unsigned char *a, unsigned char *b);

/* net_recvOrderSelect 0x351420, 240 bytes */
/* desc: receives the peer's three order bytes and sets each member's order position */
int net_recvOrderSelect(void)
{
    unsigned char buf[4];
    unsigned char t[4];
    unsigned char c;
    int o;
    unsigned char *m;

    net_tickTimeout();
    if (FUN_002ed2f0(buf, 4, t, &c) != 0 && c != g_9e9490) {
        o = g_9e9488 * 0x248;
        (*((unsigned char *)&g_sides[0].b28 + o)) = buf[0];
        (*((unsigned char *)&g_sides[0].b29 + o)) = buf[1];
        (*((unsigned char *)&g_sides[0].b2a + o)) = buf[2];
        m = (unsigned char *)&g_sides[0].member[0].m10 + o;
        m[buf[0] << 5] = 0;
        m[buf[1] << 5] = 1;
        m[buf[2] << 5] = 2;
        return 1;
    }
    return 0;
}
