#include "symbols.h"

extern void FUN_0019f380();
extern void snd_resetSideCharaBanks(void);
extern int file_loadCharResStep(int);
extern void heap_getFreeStats(int *a, int *b);
extern int scene_GamePlayLoadMemberStep(int, int);
extern void charRes_get(int);
extern void gfx_setTextureInfoStub(void *dst, void *src, int a, int w, int h);
extern void gfx_loadTextureStub(void *a, void *b, int c, int d);
extern void gfx_uploadTextureListStub(void *);
extern int gfx_isTexUploadDone(void);
extern char g_9b9dd0[];
extern char g_9b6dd0[];
extern struct { int a; int n; } s_3636e8;
extern int g_1dc03c0[6];
extern unsigned char g_1dc03a0[24];

/* scene_GamePlayLoadResources 0x320EF0, 768 bytes */
/* desc: Multi-step loader run by the GamePlay load step for common resources, sound banks and each team member, returning 1 when
 * done. */
int scene_GamePlayLoadResources(unsigned char *s)
{
    int a, b;
    int i;
    switch (*s) {
    case 0:
        FUN_0019f380(1);
        if (scene_GamePlayLoadCommonSpriteStep(0x30)) {
            snd_resetSideCharaBanks();
            (*s)++;
        }
        FUN_0019f380(1);
        break;
    case 1:
        if (snd_pollCommonBankLoad(2))
            *s = 3;
        break;
    case 2:
        if (snd_pollStageBankLoad(g_stageId))
            *s = 3;
        break;
    case 3:
        if (file_loadCharResStep(0x31)) {
            heap_getFreeStats(&a, &b);
            g_1dc0390 = a;
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 4:
        if (scene_GamePlayLoadMemberStep(g_1dc03c0[0], g_1dc03a0[0])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 5:
        if (scene_GamePlayLoadMemberStep(g_1dc03c0[1], g_1dc03a0[4])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 6:
        if (scene_GamePlayLoadMemberStep(g_1dc03c0[2], g_1dc03a0[8])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 7:
        if (scene_GamePlayLoadMemberStep(g_1dc03c0[3], g_1dc03a0[12])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 8:
        if (scene_GamePlayLoadMemberStep(g_1dc03c0[4], g_1dc03a0[16])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 9:
        if (scene_GamePlayLoadMemberStep(g_1dc03c0[5], g_1dc03a0[20])) {
            g_1dc03d8 = 0;
            (*s)++;
        }
        break;
    case 10:
        heap_getFreeStats(&a, &b);
        charRes_get(g_sides[0].member[0].m01);
        gfx_setTextureInfoStub(g_9b9dd0, 0, 0x500, 8, 0x80);
        for (i = 0; i < 1024; i++)
            gfx_loadTextureStub(g_9b6dd0 + i * 12, g_9b9dd0, i + 256, 0x8800000);
        s_3636e8.n = 1024;
        gfx_uploadTextureListStub(&s_3636e8);
        *s = 11;
        break;
    case 11:
        if (!gfx_isTexUploadDone())
            break;
        (*s)++;
    case 12:
        return 1;
    case 13:
        break;
    }
    return 0;
}
