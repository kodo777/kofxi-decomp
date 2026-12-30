#include "symbols.h"
extern void file_loadCharResNow(int);
extern int scene_GamePlayLoadMemberNow(unsigned char *p, int a);
extern unsigned char *g_1dc03c0[6];
extern unsigned char g_1dc03a0[24];

/* scene_GamePlayLoadCharaAssetsAll 0x3211F0, 176 bytes */
/* desc: Loads the common sprite data, a sound bank and all six team members' assets in one call. */
int scene_GamePlayLoadCharaAssetsAll(void)
{
    scene_GamePlayLoadCommonSprite(0x30);
    snd_loadBank(2);
    file_loadCharResNow(0x31);
    scene_GamePlayLoadMemberNow(g_1dc03c0[0], g_1dc03a0[0]);
    scene_GamePlayLoadMemberNow(g_1dc03c0[1], g_1dc03a0[4]);
    scene_GamePlayLoadMemberNow(g_1dc03c0[2], g_1dc03a0[8]);
    scene_GamePlayLoadMemberNow(g_1dc03c0[3], g_1dc03a0[12]);
    scene_GamePlayLoadMemberNow(g_1dc03c0[4], g_1dc03a0[16]);
    scene_GamePlayLoadMemberNow(g_1dc03c0[5], g_1dc03a0[20]);
    return 1;
}
