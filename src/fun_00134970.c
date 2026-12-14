#include "symbols.h"
#include "../include/challenge.h"

extern signed char g_35c4a0[];
extern unsigned short g_415ae0[9][4][3];
extern signed char g_9bd9f8;
extern signed char g_9bda08;
extern int menu_isCharaUnavailable(int, int, int);
extern unsigned char FUN_0013b010(unsigned char, unsigned char);

/* FUN_00134970 0x134970, 2864 bytes */
void FUN_00134970(void)
{
    unsigned char perm[6][3] = { { 0, 1, 2 }, { 0, 2, 1 }, { 1, 0, 2 }, { 1, 2, 0 }, { 2, 0, 1 }, { 2, 1, 0 } };
    int i, j;
    unsigned char c;
    Side *s;
    SideMember *m;
    signed char n;
    unsigned short r;
    unsigned char x;
    int y;
    unsigned char *p;
    int k;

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
            case 1:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x21);
                break;
            case 2:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x22);
                break;
            case 3:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x23);
                break;
            case 4:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x24);
                break;
            case 5:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x25);
                break;
            case 6:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x26);
                break;
            case 7:
                s->b05 = 1;
                side_resetTeamWithChara(i, 0x27);
                break;
            case 0:
            default:
                if (g_gameMode != 0xD) {
                    c = g_settings.playStyle;
                    if (c == 1) {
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
                    } else if (c == 3) {
                        if (g_gameMode == 7 && g_challenge.b2c != 0xFF) {
                            s->b05 = 1;
                            side_resetTeamWithChara(i, g_challenge.b2c);
                        } else {
                            s->b05 = 1;
                            side_resetTeamRandom(i);
                        }
                    } else {
                        s->b05 = 3;
                        if (c == 0) {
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
    for (i = 0; i < g_9bdaa0; i++) {
        s = &g_sides[i];
        switch (s->b0a) {
        case 1:
            if (g_settings.playStyle == 0) {
                s->b01 = 0;
            } else {
                s->b01 = 0xFF;
            }
            break;
        case 2:
            if (g_settings.playStyle == 0) {
                s->b01 = s->b05 * rand_unitFloat();
            } else {
                s->b01 = 0xFF;
            }
            break;
        }
    }
    for (i = 0; i < g_9bdaa0; i++) {
        s = &g_sides[i];
        switch (s->b0a) {
        case 1:
            s->b28 = 0;
            s->b29 = 1;
            s->b2a = 2;
            s->member[0].m10 = 0;
            s->member[1].m10 = 1;
            s->member[2].m10 = 2;
            break;
        case 2:
            if (s->b05 != 1) {
                k = (int)(6.0f * (6.0f * rand_unitFloat())) % 6;
            } else {
                k = 0;
            }
            p = perm[k];
            s->b28 = p[0];
            s->member[p[0]].m10 = 0;
            s->b29 = p[1];
            s->member[p[1]].m10 = 1;
            s->b2a = p[2];
            s->member[p[2]].m10 = 2;
            break;
        }
    }
    x = g_9bdaa0;
    for (i = 0; i < x; i++) {
        s = &g_sides[i];
        s->member[0].m01 = s->member[0].charaId;
        s->member[0].pad02[0] = s->member[0].m05;
        s->member[0].pad02[1] = s->member[0].m06;
        s->member[1].m01 = s->member[1].charaId;
        s->member[1].pad02[0] = s->member[1].m05;
        s->member[1].pad02[1] = s->member[1].m06;
        s->member[2].m01 = s->member[2].charaId;
        s->member[2].pad02[0] = s->member[2].m05;
        s->member[2].pad02[1] = s->member[2].m06;
    }
    snd_resetMemberBanks();
}
