/* NON-MATCHING best attempt: best 99.9%: (header now has i4c, pad4c casts replaced so the attempt compiles) remaining: j/c swapped s2/s1 in the g_challenge.b2d j-loop (target j=s2, c=s1, b2d strength-reduced to s6) + slti at vs v0 at the c>40 test in case 0x10 + jtbl name. Tried this round (no gain or worse): pragma opt_common_subs off (size change, much worse), static inline member_set helper for the loop body (worse, shifts s3/s4), block-local c in the loop (worse), separate counter k (no change), c assigned first in the body (99.5%) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_LeaderSelectDirectorLoop FUN_00136040_shared_h
#define side_resetTeamWithChara FUN_00137130_shared_h
#define menu_colorFromButtons FUN_0013b150_shared_h
#define side_resetTeamRandom FUN_0013b420_shared_h
#define snd_cancelAfsRead FUN_0014bd10_shared_h
#define snd_pollCommonBankLoad FUN_0014bd50_shared_h
#define side_clearBonusCounters FUN_0019fe60_shared_h
#define gfx_requestTexUploadStub FUN_003036d0_shared_h
#include "symbols.h"
#undef scene_LeaderSelectDirectorLoop
#undef side_resetTeamWithChara
#undef menu_colorFromButtons
#undef side_resetTeamRandom
#undef snd_cancelAfsRead
#undef snd_pollCommonBankLoad
#undef side_clearBonusCounters
#undef gfx_requestTexUploadStub
#include "../include/challenge.h"

extern unsigned char g_4158c0;
extern int g_4158d8, g_4158e4, g_4158f0, g_4158fc, g_415908, g_415914, g_415920;
extern int g_415930, g_415934, g_415938, g_41593c, g_415940, g_415944, g_415948;
extern signed char g_35c4a0[];
extern unsigned short g_415ae0[9][4][3];
extern signed char g_9bd9f8;
extern signed char g_9bda08;
extern char s_35d838[], s_35d450[], s_35d470[], s_3dc610[];
extern void director_resetBanks();
extern int gfx_isTexUploadDone();
extern void gfx_requestTexUploadStub();
extern int menu_isCharaUnavailable(int, int, int);
extern void side_resetTeamWithChara(int, int);
extern void side_resetTeamRandom(int);
extern int snd_pollCommonBankLoad(int);
extern void snd_cancelAfsRead(void);
extern void scene_LeaderSelectDirectorLoop(int);
extern void FUN_001369a0(int);
extern void side_clearBonusCounters(int);
extern unsigned char menu_colorFromButtons(unsigned short);
extern unsigned char FUN_0013b010(unsigned char, unsigned char);

/* FUN_001354a0 0x1354A0, 2976 bytes */
void FUN_001354a0(int arg)
{
    unsigned char c;
    int i, j;
    Side *s;
    SideMember *m;
    unsigned char tmp[7];
    signed char n;
    unsigned short r;
    unsigned char t;
    unsigned char x;
    int y;

    switch (g_4158c0) {
    case 0:
        for (i = 0; i < g_9bdaa0; i++) {
            s = &g_sides[i];
            if (s->b0a == 1 && !(s->b50 & 8)) {
                n = 11.0f * rand_unitFloat();
                for (j = 0; j < 3; j++) {
                    m = &s->member[j];
                    switch (m->m00) {
                    case 0:
                        break;
                    case 1:
                        do {
                            r = 48.0f * rand_unitFloat();
                        } while (menu_isCharaUnavailable(i, r, 1));
                        m->charaId = r;
                        break;
                    case 2:
                        m->charaId = g_35c4a0[n * 3 + j];
                        break;
                    }
                }
            }
        }
        for (i = 0; i < g_9bdaa0; i++) {
            s = &g_sides[i];
            switch (s->b0a) {
            case 1:
                if (s->b05 == 1) {
                    s->member[1].charaId = s->member[0].charaId;
                    s->member[2].charaId = s->member[0].charaId;
                }
                if ((s->b50 & 2) && g_settings.playStyle == 0 && (s->b02 & 1)) {
                    s->b01 = s->b05 * rand_unitFloat();
                }
                break;
            case 2:
            default:
                switch (g_9bda08) {
                case 0:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x21);
                    break;
                case 1:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x22);
                    break;
                case 2:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x23);
                    break;
                case 3:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x24);
                    break;
                case 4:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x25);
                    break;
                case 5:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x26);
                    break;
                case 6:
                    s->b05 = 1;
                    side_resetTeamWithChara(i, 0x27);
                    break;
                case 7:
                default:
                    if (g_gameMode != 0xD) {
                        t = g_settings.playStyle;
                        if (t == 1) {
                            if (g_gameMode == 7 && (y = g_challenge.b2c) != 0xFF) {
                                if (y == 0xF0) {
                                    s->b05 = 3;
                                    g_settings.playStyle = 0;
                                    goto reset;
                                }
                                s->b05 = 1;
                                side_resetTeamWithChara(i, (unsigned char)y);
                                break;
                            }
                            s->b05 = 1;
                            side_resetTeamWithChara(i, (unsigned char)g_415ae0[g_9bd9f8][i][(unsigned char)(3.0f * rand_unitFloat())]);
                        } else if (t == 3) {
                            if (g_gameMode == 7 && g_challenge.b2c != 0xFF) {
                                s->b05 = 1;
                                side_resetTeamWithChara(i, g_challenge.b2c);
                            } else {
                                s->b05 = 1;
                                side_resetTeamRandom(i);
                            }
                        } else {
                            s->b05 = 3;
                            if (t == 0) {
                                if (g_gameMode == 7 && (y = g_challenge.b2c) != 0xFF) {
                                    if (g_challenge.b30 == 1) {
                                        s->b05 = 1;
                                        if ((unsigned char)y == 0xFE) {
                                            side_resetTeamWithChara(i, (unsigned char)g_415ae0[g_9bd9f8][i][(unsigned char)(3.0f * rand_unitFloat())]);
                                        } else {
                                            side_resetTeamWithChara(i, (unsigned char)y);
                                        }
                                        break;
                                    }
                                    s->b01 = 0;
                                    s->member[0].m05 = 0xFF;
                                    s->member[0].charaId = 0xFF;
                                    s->member[1].m05 = 0xFF;
                                    s->member[1].charaId = 0xFF;
                                    s->member[2].m05 = 0xFF;
                                    s->member[2].charaId = 0xFF;
                                    for (j = 0; j < 3; j++) {
                                        m = &s->member[j];
                                        m->m00 = 0;
                                        m->m05 = 0xFF;
                                        c = g_challenge.b2d[j];
                                        x = menu_colorFromButtons(0x100);
                                        x = FUN_0013b010(c, x);
                                        m->charaId = c;
                                        m->m05 = x;
                                        m->m06 = x;
                                    }
                                    s->b0a = 2;
                                    s->i44 = 0;
                                    s->i48 = 0;
                                    s->i4c = 0;
                                    side_clearBonusCounters(i);
                                    break;
                                }
                                s->b01 = s->b05 * rand_unitFloat();
                            } else {
                                s->b01 = 0xFF;
                            }
                        reset:
                            s->member[0].m05 = 0xFF;
                            s->member[0].charaId = 0xFF;
                            s->member[1].m05 = 0xFF;
                            s->member[1].charaId = 0xFF;
                            s->member[2].m05 = 0xFF;
                            s->member[2].charaId = 0xFF;
                            for (j = 0; j < 3; j++) {
                                m = &s->member[j];
                                m->m00 = 0;
                                m->m05 = 0xFF;
                                c = (unsigned char)g_415ae0[g_9bd9f8][i][j];
                                x = menu_colorFromButtons(0x100);
                                x = FUN_0013b010(c, x);
                                m->charaId = c;
                                m->m05 = x;
                                m->m06 = x;
                            }
                        }
                    }
                    break;
                }
                s->b0a = 2;
                s->i44 = 0;
                s->i48 = 0;
                s->i4c = 0;
                side_clearBonusCounters(i);
                break;
            }
        }
        i = 0;
        s = g_sides;
        do {
            s->member[0].m10 = 0xFF;
            i++;
            s->b28 = 0xFF;
            s->member[1].m10 = 0xFF;
            s->b29 = 0xFF;
            s->member[2].m10 = 0xFF;
            s->b2a = 0xFF;
            s++;
        } while (i < 4);
        tmp[0] = 0;
        tmp[1] = g_sides[0].member[0].charaId + 1;
        tmp[2] = g_sides[0].member[1].charaId + 1;
        tmp[3] = g_sides[0].member[2].charaId + 1;
        tmp[4] = g_sides[1].member[0].charaId + 1;
        tmp[5] = g_sides[1].member[1].charaId + 1;
        tmp[6] = g_sides[1].member[2].charaId + 1;
        for (i = 0; i < 7; i++) {
            if (tmp[i] >= 48)
                tmp[i] = 48;
        }
        director_resetBanks();
        g_4158c0 = 0x10;
        g_415bf8 = 0;
        /* fall through */
    case 0x10:
        file_setPackSlot(2, file_loadFileToNewBlock(s_3dc610, 0x500000));
        for (i = 0; i < 7; i++) {
            c = tmp[i];
            if (c > 40)
                (&g_415930)[i] = file_getPackEntry(2, c);
            else
                (&g_415930)[i] = file_getPackEntry(2, c + 1);
        }
        g_4158c0 = 0x20;
        break;
    case 0x20:
        g_4158d8 = g_415930;
        g_4158e4 = g_415934;
        g_4158f0 = g_415938;
        g_4158fc = g_41593c;
        g_415908 = g_415940;
        g_415914 = g_415944;
        g_415920 = g_415948;
        g_4158c0 = 0x21;
        /* fall through */
    case 0x21:
        gfx_requestTexUploadStub(s_35d838);
        g_4158c0 = 0x22;
        break;
    case 0x22:
        if (gfx_isTexUploadDone()) {
            g_4158c0 = 0x30;
            file_resetLoadStatus();
            file_clearLoadBuffers();
        }
        break;
    case 0x30:
        FUN_003221b0(file_getPackEntry(2, 0), 0, s_35d838, s_35d450, s_35d470, 0, 0);
        file_clearLoadBuffers();
        g_4158c0 = 0x40;
        snd_cancelAfsRead();
        break;
    case 0x40:
        if (snd_pollCommonBankLoad(1)) {
            g_4158c0 = 0;
            if (g_settings.playStyle == 0)
                scene_change(scene_LeaderSelectDirectorLoop, arg);
            else
                scene_change(FUN_001369a0, arg);
        }
        break;
    }
}
