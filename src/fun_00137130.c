#include "symbols.h"
extern unsigned char FUN_0013b010(unsigned char a, unsigned char b);

/* side_resetTeamWithChara 0x137130, 304 bytes */
/* desc: resets a side's leader fields and sets all three member slots to the given chara */
void side_resetTeamWithChara(int arg0, int arg1)
{
    int i;
    Side *s;
    unsigned char *p;
    unsigned char *q;
    unsigned char v;

    if (g_settings.playStyle == 0) {
        g_sides[arg0].b01 = 0;
    } else {
        g_sides[arg0].b01 = 0xFF;
    }
    g_sides[arg0].b02 = 0;
    s = &g_sides[arg0];
    s->member[0].m05 = 0xFF;
    s->member[0].charaId = 0xFF;
    s->member[1].m05 = 0xFF;
    s->member[1].charaId = 0xFF;
    s->member[2].m05 = 0xFF;
    s->member[2].charaId = 0xFF;
    p = (unsigned char *)s;
    for (i = 0; i < 3; i++) {
        p[0x14C] = 0;
        q = p + 0x14C;
        if (i != 0) {
            q[4] = arg1;
            q[5] = 0;
            q[6] = 0;
        } else {
            q[4] = arg1;
            q[5] = 0xFF;
            v = menu_colorFromButtons(0x100);
            v = FUN_0013b010(arg1, v);
            q[5] = v;
            q[6] = v;
        }
        p += 0x20;
    }
}
