#include "symbols.h"

extern void menu_resetRandomCharaPool(unsigned char a);
extern unsigned char FUN_0013b010(unsigned char a, int b);
extern int scene_GamePlayLoadMemberNow(unsigned char *p, int a);

/* practice_pickRandomSideTeam 0x33E0B0, 192 bytes */
/* desc: Picks three random characters for one side and loads them, without releasing the old ones first. */
void practice_pickRandomSideTeam(unsigned char arg)
{
    unsigned char *p;
    unsigned char idx;
    unsigned char r;
    unsigned char v;
    int i;
    int n;

    if (arg & 1) {
        p = (unsigned char *)&g_sides[1];
    } else {
        p = (unsigned char *)&g_sides[0];
    }
    v = (arg & 1) ? 3 : 0;
    menu_resetRandomCharaPool(arg);
    n = v;
    for (i = 0; i < 3; i++) {
        v = menu_pickRandomPoolChara();
        r = FUN_0013b010(v, 256);
        p[0x150] = v;
        p[0x14d] = v;
        p[0x151] = r;
        p[0x14e] = r;
        p[0x152] = r;
        scene_GamePlayLoadMemberNow(p + 0x14c, n);
        p += 0x20;
        n++;
    }
}
