#include "symbols.h"
#include "scene.h"
#include "../include/scene.h"
extern unsigned char FUN_0013b010(unsigned char a, int b);
extern void side_releaseMemberCharRes(void *p, int a);
extern void scene_GamePlayLoadMemberNow(void *p, int a);

/* side_setRandomCpuTripleChara 0x13B5E0, 320 bytes */
/* desc: Gives the CPU side one randomly drawn character in all three member slots and reloads sprites and sound banks. */
void side_setRandomCpuTripleChara(void)
{
    Side *a;
    Side *b;
    int base;
    unsigned char t;
    unsigned char c;
    unsigned char r;
    int f;

    f = sides_getCpuMask() & 1;
    a = f ? &g_sides[0] : &g_sides[1];
    b = f ? &g_sides[1] : &g_sides[0];
    base = f ? 0 : 3;
    t = base;
    c = menu_drawRandomChara();
    if (b->member[0].m01 != a->member[0].m01) {
        side_releaseMemberCharRes(&a->member[0], (unsigned char)t);
        side_releaseMemberCharRes(&a->member[1], (unsigned char)t + 1);
        side_releaseMemberCharRes(&a->member[2], (unsigned char)t + 2);
    }
    r = FUN_0013b010(c, 0);
    a->member[0].charaId = c;
    a->member[0].m01 = c;
    a->member[1].charaId = c;
    a->member[1].m01 = c;
    a->member[2].charaId = c;
    a->member[2].m01 = c;
    a->member[0].m05 = r;
    a->member[0].pad02[0] = r;
    a->member[1].m05 = r;
    a->member[1].pad02[0] = r;
    a->member[2].m05 = r;
    a->member[2].pad02[0] = r;
    scene_GamePlayLoadMemberNow(&a->member[0], (unsigned char)t);
    scene_GamePlayLoadMemberNow(&a->member[1], (unsigned char)t + 1);
    scene_GamePlayLoadMemberNow(&a->member[2], (unsigned char)t + 2);
    snd_reloadAllMemberBanks();
}
