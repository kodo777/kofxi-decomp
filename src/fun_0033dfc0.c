#include "symbols.h"
extern void menu_resetRandomCharaPool(void);
extern unsigned char FUN_0013b010(unsigned char a, int b);
extern int scene_GamePlayLoadMemberNow(unsigned char *p, int a);

/* practice_rerollSideTeam 0x33DFC0, 240 bytes */
/* desc: Releases one side's character resources, picks three new random characters for it and loads them. */
void practice_rerollSideTeam(unsigned char a)
{
    unsigned char *s0;
    unsigned char n;
    int i;
    int m;
    unsigned char f = a & 1;
    unsigned char c, d;

    s0 = f ? (unsigned char *)&g_sides[1] : (unsigned char *)&g_sides[0];
    f = f ? 3 : 0;
    n = f;
    practice_releaseUnsharedMemberRes(a, 0);
    practice_releaseUnsharedMemberRes(a, 1);
    practice_releaseUnsharedMemberRes(a, 2);
    menu_resetRandomCharaPool();
    m = n;
    for (i = 0; i < 3; i++) {
        c = menu_pickRandomPoolChara();
        d = FUN_0013b010(c, 256);
        s0[0x150] = c;
        s0[0x14D] = c;
        s0[0x151] = d;
        s0[0x14E] = d;
        s0[0x152] = d;
        scene_GamePlayLoadMemberNow(s0 + 0x14C, m);
        s0 += 0x20;
        m++;
    }
}
