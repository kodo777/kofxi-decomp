#include "symbols.h"
extern void scene_CharaSelectCursorTask(void);
#include "../include/scene.h"

typedef struct { int i0; unsigned short h4, h6, h8, ha; unsigned char bc, bd; unsigned char pe[5]; unsigned char b13; unsigned char pf[4]; float f18; } TA;
typedef struct { int i0; short h4, h6; float f8; } TB;
typedef struct { int i0; short pad[2]; short h8, ha; float fc; } TC;
extern char s_3dc500[], s_3dc508[], s_3dc510[], s_3dc518[], s_3dc528[], s_3dc538[], s_3dc540[];
extern char s_35d840[];
extern int g_415958;
extern int g_415950;
extern int g_415608;
extern unsigned short g_415960;
extern short g_415968, g_41596a, g_415978, g_41597a;
extern unsigned short g_415980[];
extern signed char g_35c4a0[];
extern void gfx_bindTextureStub(char *);
extern void gfx_setPaletteFormatStub(int);
extern void gfx_setPaletteBankStub(int, int);
extern int director_isCtrlDone(int, int);
extern int director_isCtrlActive(int, int);
extern void FUN_0014e3f0(int, int);
extern void scene_CharaSelectSetChallengeChara(int, void *);

/* scene_CharaSelectDirectorLoop 0x131480, 2032 bytes */
/* desc: chara select state machine; creates the 1P CTRL and 2P CTRL tasks and runs the timers */
void scene_CharaSelectDirectorLoop(int arg)
{
    int i, j;
    unsigned short *p;
    TA *a;
    TB *b;
    TC *c;

    switch (g_415958) {
    case 0:
        side_resetByMode();
        gfx_bindTextureStub(s_35d840);
        gfx_setPaletteFormatStub(0);
        gfx_setKeyedTableEntry(0x100, 0x100, g_415608);
        gfx_setKeyedTableEntry(0x200, 0x100, g_415608 + 0xA00);
        gfx_setPaletteBankStub(7, 0x10);
        gfx_setPaletteBankStub(0xC, 0x20);
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        director_resetSlots();
        director_createCtrlTask(1, 1, 0);
        director_createCtrlTask(0, 1, 0);
        director_createCtrlTask(3, 1, 0);
        director_createCtrlTask(2, 1, 0);
        FUN_0014e3f0(0x40A, 0);
        FUN_0014e3f0(0x164, 0);
        i = 0;
        p = g_415980;
        do {
            p[0] = 0xFF;
            i++;
            p[1] = 0xFF;
            p[2] = 0xFF;
            p += 3;
        } while (i < 4);
        for (i = 0; i < 4; i++) {
            int r = 11.0f * rand_unitFloat();
            if (!(g_sides[i].b50 & 8)) {
                for (j = 0; j < 3; j++) {
                    if (g_sides[i].member[j].charaId != 0xFF) {
                        switch (g_sides[i].member[j].m00) {
                        case 0:
                            break;
                        case 1:
                            g_sides[i].member[j].charaId = scene_CharaSelectMoveCursor(i, g_sides[i].member[j].charaId, 4);
                            break;
                        case 2:
                            g_sides[i].member[j].charaId = g_35c4a0[r * 3 + j];
                            break;
                        }
                    }
                }
            }
        }
        g_415958 = 1;
        break;
    case 1:
        if (!director_isCtrlDone(0, 0))
            break;
        g_415958 = 0x10;
        /* fall through */
    case 0x10:
        if (g_gameMode == 0xD)
            net_resetTimeout();
        a = task_create(scene_CharaSelectCursorTask, s_3dc500, 12, 28, 0)->work;
        a->i0 = 0;
        a->h6 = 0;
        a->h4 = 0;
        a->f18 = director_getSpriteDepth(0x5e, 0);
        a->ha = 0;
        a->bc = 0;
        a->h8 = 0;
        a->b13 = 0;
        a->bd = a->h4;
        if (g_gameMode == 7)
            scene_CharaSelectSetChallengeChara(0, a);
        if (g_gameMode == 0xD && net_isLobbyTypeZero() && g_sides[0].b0a == 1)
            a->bc = 1;
        a = task_create(scene_CharaSelectCursorTask, s_3dc508, 12, 28, 0)->work;
        a->i0 = 1;
        a->h6 = 0;
        a->h4 = 5;
        a->ha = 0;
        a->f18 = director_getSpriteDepth(0x68, 0);
        a->bc = 0;
        a->h8 = 0;
        a->b13 = 0;
        a->bd = a->h4;
        if (g_gameMode == 7)
            scene_CharaSelectSetChallengeChara(1, a);
        if (g_gameMode == 0xD && net_isLobbyTypeZero() && g_sides[1].b0a == 1)
            a->bc = 1;
        b = task_create(scene_CharaSelectPickedTeamTask, s_3dc510, 12, 12, 0)->work;
        b->i0 = 0;
        b->h4 = 0;
        b->h6 = 0;
        b->f8 = director_getSpriteDepth(0x6c, 0);
        b = task_create(scene_CharaSelectPickedTeamTask, s_3dc510, 12, 12, 0)->work;
        b->i0 = 1;
        b->h4 = 0;
        b->h6 = 0;
        b->f8 = director_getSpriteDepth(0x6f, 0);
        b = task_create(scene_CharaSelectSideSpriteListTask, s_3dc518, 12, 12, 0)->work;
        b->i0 = 0;
        b->h4 = 0;
        b->h6 = 0;
        b->f8 = director_getSpriteDepth(0x72, 0);
        b = task_create(scene_CharaSelectSideSpriteListTask, s_3dc528, 12, 12, 0)->work;
        b->i0 = 1;
        b->h4 = 0;
        b->h6 = 0;
        b->f8 = director_getSpriteDepth(0x73, 0);
        c = task_create(scene_CharaSelectPortraitTask, s_3dc538, 12, 16, 0)->work;
        c->i0 = 0;
        c->h8 = 0;
        c->ha = 0;
        c->fc = director_getSpriteDepth(3, 0);
        c = task_create(scene_CharaSelectPortraitTask, s_3dc540, 12, 16, 0)->work;
        c->i0 = 1;
        c->h8 = 0;
        c->ha = 0;
        c->fc = director_getSpriteDepth(5, 0);
        g_415958 = 0x11;
        break;
    case 0x11:
        if (menu_hasAnyCharaUnlock()) {
            if (!director_isCtrlActive(4, 0))
                director_createCtrlTask(4, 1, 0);
        } else {
            if (director_isCtrlActive(4, 0))
                director_killCtrlTask(4, 0);
        }
        if (g_gameMode == 0xD) {
            g_41597a--;
            if (g_41597a < 0) {
                g_41597a = 60;
                g_415978--;
            }
        }
        if (g_415978 < 0) {
            side_setReady();
            g_415960 = 1;
            g_415978 = 0;
        }
        if (g_415bf8 == 3) {
            side_setReady();
            g_41596a = 60;
            g_415968 = 0;
            g_415960 = 0;
            g_415958 = 0x12;
        }
        break;
    case 0x12:
        g_41596a--;
        if (g_41596a < 0) {
            g_41596a = 60;
            g_415968--;
        }
        if (g_415968 < 0) {
            g_415960 = 1;
            g_415968 = 0;
        }
        if (g_415960)
            g_415958 = 0x13;
        break;
    case 0x13:
        snd_startFade0();
        director_createCtrlTask(5, 1, 0);
        g_415958 = 0x14;
        break;
    case 0x14:
        if (director_isCtrlDone(5, 0))
            g_415958 = 0x30;
        break;
    case 0x30:
        g_415950 = 1;
        gfx_setFadeColors(0, 0, 0);
        break;
    }
}
