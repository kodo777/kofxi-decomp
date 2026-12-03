#include "symbols.h"
#include "challenge.h"
#include "scene.h"
#include "../include/scene.h"
extern unsigned char FUN_0013b010(unsigned char a, int b);
extern void side_releaseMemberCharRes(void *p, int a);
extern void scene_GamePlayLoadMemberNow(void *p, int a);
extern unsigned char g_3d985f[];

/* side_setChallengeCpuTripleChara 0x13B720, 368 bytes */
/* desc: Fills the CPU side's three slots with one character, taken from the challenge table when flag 0x100 is set and drawn at
 * random otherwise. */
void side_setChallengeCpuTripleChara(void)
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
    if ((*(volatile unsigned int *)&g_challenge.flags) & 0x100) {
        c = g_3d985f[(*(volatile unsigned char *)&g_challenge.b0a)];
    } else {
        c = menu_drawRandomChara();
    }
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
