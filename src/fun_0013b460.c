#include "symbols.h"

extern float rand_unitFloat(void);
extern unsigned char sides_getCpuMask(void);
extern void side_releaseMemberCharRes(void *p, int n);
extern void scene_GamePlayLoadMemberNow(void *p, int n);
extern int menu_isCharaUnavailable(int a, int b, int c);
extern void snd_reloadAllMemberBanks(void);

static inline void reroll(int t)
{
    int flag = t != 0;
    char *s;
    unsigned char base;
    if (t) {
        s = (char *)&g_sides[1];
    } else {
        s = (char *)&g_sides[0];
    }
    base = t ? 3 : 0;
    if (*(unsigned char *)(s + 0x14c) != 0) {
        unsigned char a = base;
        unsigned char v;
        side_releaseMemberCharRes(s + 0x14c, a);
        side_releaseMemberCharRes(s + 0x16c, a + 1);
        side_releaseMemberCharRes(s + 0x18c, a + 2);
        do {
            v = 48.0f * rand_unitFloat();
        } while ((unsigned char)menu_isCharaUnavailable((unsigned char)flag, v, 1));
        *(unsigned char *)(s + 0x150) = v;
        *(unsigned char *)(s + 0x14d) = v;
        *(unsigned char *)(s + 0x170) = v;
        *(unsigned char *)(s + 0x16d) = v;
        *(unsigned char *)(s + 0x190) = v;
        *(unsigned char *)(s + 0x18d) = v;
        scene_GamePlayLoadMemberNow(s + 0x14c, a);
        scene_GamePlayLoadMemberNow(s + 0x16c, a + 1);
        scene_GamePlayLoadMemberNow(s + 0x18c, a + 2);
        snd_reloadAllMemberBanks();
    }
}

/* FUN_0013b460 0x13B460, 384 bytes */
void FUN_0013b460(void)
{
    reroll(sides_getCpuMask() & 1);
}
