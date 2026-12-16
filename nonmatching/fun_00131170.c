/* NON-MATCHING best attempt: best 89.8%: 89.7->89.8 by making the ten case-0 byte globals (g_4159a0..b8) volatile in the unit: stores now in source order like target. Remaining: constant colouring in case 0 - target 1=a3, 0xff=a2, 3=a1, ps=a0; ours 1=v0 because its CSE temp n50 has degree 28 >= k=25 so it is coloured first. Tried: reading g_settings.playStyle directly in the loop (90.5% but dispatch reg a1 vs a2, 1 still v0); #pragma opt_propagation off (83.7%, code grows). Next: find what extends the 1-constant's live range (fallthrough into case 0x10?) or permuter */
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
extern volatile unsigned char g_4159a0, g_4159a1, g_4159a2, g_4159a3, g_4159a9, g_4159aa;
extern volatile unsigned char g_4159a8, g_4159b0, g_4159b1, g_4159b8;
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
/* FUN_00131170 0x131170, 784 bytes */
void FUN_00131170(int arg)
{
    int st = g_415958;
    unsigned char ps;
    int i;
    Side *s;

    switch (st) {
    case 0:
        g_4159b0 = 0;
        g_4159b1 = 1;
        g_4159b8 = 0;
        g_4159a8 = 0;
        g_4159a9 = 1;
        g_4159a0 = 0xFF;
        g_415958 = 0x10;
        g_4159aa = 0xFF;
        g_4159a1 = 0xFF;
        g_4159a2 = 0xFF;
        g_4159a3 = 0xFF;
        ps = g_settings.playStyle;
        for (i = 0, s = g_sides; i < 4; i++, s++) {
            if (!(s->b50 & 1) || s->b0a != 1) {
                s->member[0].m01 = 0xFF;
                s->member[0].charaId = 0xFF;
                s->member[1].m01 = 0xFF;
                s->member[1].charaId = 0xFF;
                s->member[2].m01 = 0xFF;
                s->member[2].charaId = 0xFF;
                s->b05 = 3;
                if (ps == 1 || ps == 3) {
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
            int *src = g_4159c0;
            T610 *dst = g_415610;
            unsigned u;
            for (u = 0; u < 54; u++) {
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
        FUN_003221b0(file_getPackEntry(1, 0), 0, s_35d840, s_35c8a0, s_35c960, 0, 0);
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
