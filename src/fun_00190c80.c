#include "symbols.h"
extern void FUN_0018f8d0(int a, int b);
extern void FUN_001900c0(int a);

/* hud_sideGaugeBarsTask 0x190C80, 160 bytes */
/* desc: Per-side task that draws a gauge bar for each of up to three members, followed by the side's stun gauge bar. */
void hud_sideGaugeBarsTask(int *arg)
{
    int s = *(int *)arg[4] & 1;
    unsigned char *p;
    FUN_0018f8d0(s, 0);
    p = (unsigned char *)((char *)&g_sides[0].b05 + s * 0x248);
    if (*p >= 2) {
        FUN_0018f8d0(s, 1);
    }
    if (*p >= 3) {
        FUN_0018f8d0(s, 2);
    }
    FUN_001900c0(s);
}
