#include "symbols.h"
extern int           g_415958;
extern unsigned char g_4159a0[];
extern unsigned char g_4159a8[];
extern unsigned char g_4159b0[];
extern unsigned char g_4159b8;
extern int           g_4159c0[];
extern int           g_415608;
typedef struct T610 { int a, b, c; } T610;
extern T610          g_415610[];
extern char s_3dc4f0[];
extern char s_35d840[];
extern char s_35c8a0[];
extern char s_35c960[];
/* scene_CharaSelectDirectorTask 0x131170, 784 bytes */
/* desc: First state of the CharaDirector task: resets the select globals, loads PACK\PS.GRC and its images, then changes to
 * scene_CharaSelectDirectorLoop. */
#pragma push
#pragma opt_unroll_loops off
#include "../include/scene.h"
typedef struct { int i0; unsigned short h4, h6, h8, ha; unsigned char bc, bd; unsigned char pe[5]; unsigned char b13; unsigned char pf[4]; float f18; } TA;
typedef struct { int i0; short h4, h6; float f8; } TB;
typedef struct { int i0; short pad[2]; short h8, ha; float fc; } TC;
extern char s_3dc500[];
extern char s_3dc508[];
extern char s_3dc510[];
extern char s_3dc518[];
extern char s_3dc528[];
extern char s_3dc538[];
extern char s_3dc540[];
extern int g_415950;
extern unsigned short g_415960;
extern short g_415968;
extern short g_41596a;
extern short g_415978;
extern short g_41597a;
extern unsigned short g_415980[];
extern signed char g_35c4a0[];
extern unsigned char g_415aa0[64];
/* K&R-style, as its definition (0x131E40) */
#define T(i, k) (((unsigned char *)g_35c550)[(unsigned short)(i) * 10 + (k)])
#define R(i, k) (((unsigned char *)g_35c550)[(i) * 10 + (k)])
#define STEP(a, b)                    \
    do {                              \
        x = T(s0, a);                 \
        s0 = x;                       \
        if (s1 == x) {                \
            x = R(R(x, a), b);        \
            s0 = x;                   \
            s1 = x;                   \
        }                             \
    } while (menu_isCharaUnavailable(player, x, 0))


extern void director_resetBanks(void);
extern int  gfx_isTexUploadDone(void);
extern void scene_CharaSelectCursorTask(void);
extern void gfx_bindTextureStub(char *);
extern void gfx_setPaletteFormatStub(int);
extern void gfx_setPaletteBankStub(int, int);
extern int director_isCtrlDone(int, int);
extern int director_isCtrlActive(int, int);
extern void FUN_0014e3f0(int, int);
extern void scene_CharaSelectSetChallengeChara(int, void *);
extern void debug_nameStub(char *s);
extern void file_freeLoadSlots(void);
extern int menu_isCharaUnavailable();
void scene_CharaSelectDirectorTask(int arg);
void scene_CharaSelectDirectorLoop(int arg);
void scene_CharaSelectRelease(void);
int menu_hasAnyCharaUnlock(void);
void menu_clearRandomTeamWork(void);
unsigned int scene_CharaSelectMoveCursor(int player, unsigned short id, int mode);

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
#pragma pop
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
/* scene_CharaSelectRelease 0x131C70, 96 bytes */
/* desc: frees chara select resources and clears its tables; called from the chara select exit */
void scene_CharaSelectRelease(void)
{
    unsigned int i;
    int *p;

    debug_nameStub(s_35d840);
    file_freePackSlot(1);
    p = g_4159c0;
    i = 0;
    do {
        i++;
        *p = 0;
        p++;
    } while (i < 54);
    g_415608 = 0;
    file_freeLoadSlots();
}
/* desc: Returns 1 if any of the tested unlock bits in g_debugFlags or the chara unlock mask g_415a98 is set. */
int menu_hasAnyCharaUnlock(void) {
    int r = 0;
    if (g_debugFlags & 0x1) r = 1;
    if (g_debugFlags & 0x2) r = 1;
    if (g_debugFlags & 0x4) r = 1;
    if (g_debugFlags & 0x8) r = 1;
    if (g_debugFlags & 0x10) r = 1;
    if (g_debugFlags & 0x20) r = 1;
    if (g_debugFlags & 0x40) r = 1;
    if (g_415a98 & 0x1) r = 1;
    if (g_415a98 & 0x2) r = 1;
    if (g_415a98 & 0x4) r = 1;
    if (g_415a98 & 0x8) r = 1;
    if (g_415a98 & 0x10) r = 1;
    if (g_415a98 & 0x20) r = 1;
    if (g_415a98 & 0x40) r = 1;
    if (g_415a98 & 0x80) r = 1;
    if (g_415a98 & 0x100) r = 1;
    if (g_415a98 & 0x200) r = 1;
    if (g_415a98 & 0x400) r = 1;
    if (g_415a98 & 0x800) r = 1;
    if (g_415a98 & 0x1000) r = 1;
    if (g_415a98 & 0x2000) r = 1;
    return r;
}
/* menu_isCharaUnavailable 0x131E40, 1024 bytes */
static inline int sub(unsigned short id, int flag)
{
    int r = 0;

    if (flag) {
        if (*(signed char *)g_35c550[id] == -1) {
            r = 1;
        }
    }
    if (*(signed char *)g_35c550[id] > 0) {
        switch (id) {
        case 33:
            if (!(g_415a98 & 0x1)) r = 1;
            if (g_debugFlags & 0x1) r = 0;
            break;
        case 34:
            if (!(g_415a98 & 0x2)) r = 1;
            if (g_debugFlags & 0x2) r = 0;
            break;
        case 35:
            if (!(g_415a98 & 0x4)) r = 1;
            if (g_debugFlags & 0x4) r = 0;
            break;
        case 36:
            if (!(g_415a98 & 0x8)) r = 1;
            if (g_debugFlags & 0x8) r = 0;
            break;
        case 37:
            if (!(g_415a98 & 0x10)) r = 1;
            if (g_debugFlags & 0x10) r = 0;
            break;
        case 38:
            if (!(g_415a98 & 0x20)) r = 1;
            if (g_debugFlags & 0x20) r = 0;
            break;
        case 39:
            if (!(g_415a98 & 0x40)) r = 1;
            if (g_debugFlags & 0x40) r = 0;
            break;
        case 40:
            break;
        case 41:
            if (!(g_415a98 & 0x80)) r = 1;
            break;
        case 42:
            if (!(g_415a98 & 0x100)) r = 1;
            break;
        case 43:
            if (!(g_415a98 & 0x200)) r = 1;
            break;
        case 44:
            if (!(g_415a98 & 0x400)) r = 1;
            break;
        case 45:
            if (!(g_415a98 & 0x800)) r = 1;
            break;
        case 46:
            if (!(g_415a98 & 0x1000)) r = 1;
            break;
        case 47:
            if (!(g_415a98 & 0x2000)) r = 1;
            break;
        }
    }
    return r;
}

static inline int team(int player, unsigned short id, int r)
{
    int i;

    if (r == 0 && !(g_debugFlags & 0x80)) {
        for (i = 0; i < 3; i++) {
            if (id == ((unsigned char *)g_sides)[player * 584 + i * 32 + 0x150]) r = 1;
        }
    }
    if (r == 0 && id == 47) {
        for (i = 0; i < 3; i++) {
            if (((unsigned char *)g_sides)[player * 584 + i * 32 + 0x150] == 30) r = 1;
        }
    }
    if (r == 0 && id == 30) {
        for (i = 0; i < 3; i++) {
            if (((unsigned char *)g_sides)[player * 584 + i * 32 + 0x150] == 47) r = 1;
        }
    }
    return r;
}

/* desc: returns 1 if the chara is locked or already in the side's team */
int menu_isCharaUnavailable(player, id, flag)   /* K&R-style definition: its callers declare (int, int, int) and pass ids unmasked */
    int player;
    unsigned short id;
    int flag;
{
    int r;

    r = sub(id, flag);
    return team(player, id, r);
}
/* menu_clearRandomTeamWork 0x132240, 80 bytes */
/* desc: Zeroes the 64-byte buffer at g_415aa0 (just before the random team table) at the start of menu_buildRandomTeams. */
void menu_clearRandomTeamWork(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        g_415aa0[i] = 0;
    }
}
/* scene_CharaSelectMoveCursor 0x132290, 832 bytes */
/* desc: Returns the new chara id after a cursor step, random pick or alternate toggle, skipping unavailable characters. */
unsigned int scene_CharaSelectMoveCursor(int player, unsigned short id, int mode)
{
    unsigned short s1 = id;
    unsigned int s0 = id;
    unsigned int x;

    switch (mode) {
    case 0:
        STEP(6, 9);
        break;
    case 1:
        STEP(7, 9);
        break;
    case 2:
        STEP(8, 7);
        break;
    case 3:
        STEP(9, 7);
        break;
    case 4:
        do {
            s0 = (unsigned short)(48.0f * rand_unitFloat());
        } while (menu_isCharaUnavailable(player, s0, 1));
        break;
    case 5:
        /* the real 2D declaration (unsigned char g_35c550[][10]) makes CW
           fold the field offset into the symbol (g+9, g+7) here */
        for (;;) {
            s0 = T(s0, 9);
            if (s1 == s0) {
                s0 = g_35c550[g_35c550[s0][9]][7];
                break;
            }
            if (!menu_isCharaUnavailable(player, s0, 1))
                break;
        }
        break;
    }
    return s0;
}
