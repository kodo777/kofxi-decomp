/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_CharaSelectDirectorLoop FUN_00131480_shared_h
#define snd_cancelAfsRead FUN_0014bd10_shared_h
#define snd_pollCommonBankLoad FUN_0014bd50_shared_h
#define gfx_requestTexUploadStub FUN_003036d0_shared_h
#include "symbols.h"
#undef scene_CharaSelectDirectorLoop
#undef snd_cancelAfsRead
#undef snd_pollCommonBankLoad
#undef gfx_requestTexUploadStub

extern int           g_415958;
extern unsigned char g_4159a0[], g_4159a8[], g_4159b0[], g_4159b8;
extern int           g_4159c0[];
extern int           g_415608;
typedef struct T610 { int a, b, c; } T610;
extern T610          g_415610[];
extern char s_3dc4f0[], s_35d840[], s_35c8a0[], s_35c960[];

extern void scene_CharaSelectDirectorLoop(int);
extern void snd_cancelAfsRead(void);
extern int  snd_pollCommonBankLoad(int);
extern void director_resetBanks(void);
extern int  gfx_isTexUploadDone(void);
extern void gfx_requestTexUploadStub(char *);

#pragma opt_unroll_loops off
/* scene_CharaSelectDirectorTask 0x131170, 784 bytes */
/* desc: First state of the CharaDirector task: resets the select globals, loads PACK\PS.GRC and its images, then changes to
 * scene_CharaSelectDirectorLoop. */
void scene_CharaSelectDirectorTask(int arg)
{
    int i;
    Side *s;

    switch (g_415958) {
    case 0:
        g_4159b8 = 0;
        g_4159b0[0] = 0;
        g_4159b0[1] = 1;
        g_4159a8[0] = 0;
        g_4159a8[1] = 1;
        g_4159a8[2] = 0xFF;
        g_415958 = 0x10;
        g_4159a0[0] = 0xFF;
        g_4159a0[1] = 0xFF;
        g_4159a0[2] = 0xFF;
        g_4159a0[3] = 0xFF;
        for (i = 0, s = g_sides; i < 4; i++, s++) {
            if (!(s->b50 & 1) || s->b0a != 1) {
                s->member[0].m01 = 0xFF;
                s->member[0].charaId = 0xFF;
                s->member[1].m01 = 0xFF;
                s->member[1].charaId = 0xFF;
                s->member[2].m01 = 0xFF;
                s->member[2].charaId = 0xFF;
                s->b05 = 3;
                if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
                    s->b05 = 1;
                }
                s->b50 &= 0xFE;
            }
            s->b50 &= 0xFD;
        }
        g_415bf8 = 0;
    case 0x10:
        file_setPackSlot(1, file_loadFileToNewBlock(s_3dc4f0, 0x600000));
        {
            int *p = g_4159c0;
            unsigned k;
            for (k = 0; k < 54; k++) {
                *p = file_getPackEntry(1, k + 1);
                p++;
            }
        }
        g_415958 = 0x20;
        break;
    case 0x20:
        {
            int *src;
            T610 *dst;
            unsigned u;
            for (u = 0, src = g_4159c0, dst = g_415610; u < 54; u++) {
                dst->c = *src;
                src++;
                dst++;
            }
        }
        g_415958 = 0x21;
    case 0x21:
        gfx_requestTexUploadStub(s_35d840);
        g_415958 = 0x22;
        break;
    case 0x22:
        if (!gfx_isTexUploadDone())
            break;
        file_resetLoadStatus();
        file_clearLoadBuffers();
        g_415958 = 0x23;
        break;
    case 0x23:
        g_415608 = file_getPackEntry(1, 0x37);
        director_resetBanks();
        g_415958 = 0x30;
        break;
    case 0x30:
        director_registerSpriteBank(file_getPackEntry(1, 0), 0, s_35d840, s_35c8a0, s_35c960, 0, 0);
        file_clearLoadBuffers();
        g_415958 = 0x40;
        snd_cancelAfsRead();
        break;
    case 0x40:
        if (!snd_pollCommonBankLoad(1))
            break;
        g_415958 = 0;
        scene_change(scene_CharaSelectDirectorLoop, arg);
        break;
    }
}
