#include "symbols.h"
extern void hud_drawMemberHealthBar(int a, int b);
extern void hud_drawStunGaugeBar(int a);

/* hud_sideGaugeBarsTask 0x190C80, 160 bytes */
/* desc: Per-side task that draws a gauge bar for each of up to three members, followed by the side's stun gauge bar. */
void hud_sideGaugeBarsTask(int *arg)
{
    int s = *(int *)arg[4] & 1;
    unsigned char *p;
    hud_drawMemberHealthBar(s, 0);
    p = (unsigned char *)((char *)&g_sides[0].b05 + s * 0x248);
    if (*p >= 2) {
        hud_drawMemberHealthBar(s, 1);
    }
    if (*p >= 3) {
        hud_drawMemberHealthBar(s, 2);
    }
    hud_drawStunGaugeBar(s);
}
