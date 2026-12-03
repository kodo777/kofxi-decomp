#include "symbols.h"
#include "scene.h"

extern void side_releaseMemberCharRes(void *p, int a);

static inline void selectSide(unsigned char a) {
    g_sides[a].b06 = 1;
    g_sides[a ^ 1].b06 = 0;
    practice_rerollSideTeam(a ^ 1);
}

/* desc: Rerolls the teams of one or both sides according to practice option o8 and reloads the member sound banks. */
void practice_applyRandomTeams(int arg0) {
    Side *s1;
    switch (g_practice.o8) {
    case 0:
        snd_reloadAllMemberBanks();
        return;
    case 1:
        g_sides[0].b06 = 0;
        g_sides[1].b06 = 1;
        practice_rerollSideTeam(0);
        snd_reloadAllMemberBanks();
        return;
    case 2:
        g_sides[1].b06 = 0;
        g_sides[0].b06 = 1;
        practice_rerollSideTeam(1);
        snd_reloadAllMemberBanks();
        return;
    case 4:
        if (arg0 != 0) {
            selectSide((unsigned char)arg0 - 1);
            snd_reloadAllMemberBanks();
            return;
        }
    case 3:
        g_sides[0].b06 = 0;
        g_sides[1].b06 = 0;
        side_releaseMemberCharRes(&g_sides[0].member[0], 0);
        side_releaseMemberCharRes(&g_sides[0].member[1], 1);
        side_releaseMemberCharRes(&g_sides[0].member[2], 2);
        s1 = &g_sides[1];
        side_releaseMemberCharRes(&s1->member[0], 3);
        side_releaseMemberCharRes(&s1->member[1], 4);
        side_releaseMemberCharRes(&s1->member[2], 5);
        practice_pickRandomSideTeam(0);
        practice_pickRandomSideTeam(1);
        snd_reloadAllMemberBanks();
        return;
    }
}
