#include "symbols.h"
extern char scene_MainMenu[];
extern int g_3d1850[];
extern unsigned char g_3d1e78[];
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; char pad2[0x16]; int f; } SelEnt;   /* f: key config row */
extern char g_3d1a60[];
extern char g_3d1ac0[];
extern char g_3d1ad8[];
extern char g_3d1ae4[];
extern char g_3d1afc[];
extern Col g_3d1acc;
extern Col g_3d1af0;
extern char s_404648[];
#define GO(m) (*(signed char *)&g_gameOpts.m)
typedef struct { signed char type; char pad; short x; short y; } SEnt;
extern UiPart g_3d1b10[];
extern unsigned char g_arcadeModeLabelParts[];
extern unsigned char g_3d1e48[];
extern unsigned char g_3d1e40[];
extern unsigned char g_3d1e80[];
extern char g_3d1ce4[];
extern char g_3d1cfc[];
extern Col g_3d1cf0;
extern Col g_3d1ccc;
extern Col g_3d1e10;
extern UiPart g_3d1cc0[];
extern UiPart g_3d1cd8[];
extern UiPart g_3d1e04[];
extern UiPart g_3d1e1c[];
extern int g_3d1e90[][2];
typedef struct TData {
    char pad[0x1c];
    int f1c;
} TData;
/* K&R-style, as its definition (0x332F20) */
extern int g_1dde7f4;
extern int g_1dde7f0[];
extern unsigned char g_9cb250[];
extern char g_3d1ef0[];
extern unsigned char g_3d20c8[];
extern Col g_3d207c;
extern char g_3d2088[];
typedef struct { int pad[4]; struct { int pad[7]; int f1c; } *p; } Obj;
extern Col g_3d2058;
extern Col g_3d20ac;
extern char g_3d204c[];
extern char g_3d2064[];
extern char g_3d20a0[];
extern char g_3d20b8[];
typedef struct { unsigned short a, b, c; char pad[6]; } PEnt;
#define g_9bea20x ((PEnt *)&g_9bea20)
extern char s_404650[];
extern unsigned char g_3d1e58[];
extern unsigned char g_3d1e68[];
extern unsigned char g_35e068;
#include "menuctx.h"
#define S8(x) (*(signed char *)&(x))
typedef struct { int pad[4]; SelEnt *p; } S3347c0;
extern char g_3d20d0[];
extern Col g_3d21d8;
extern Col g_3d21c0;
extern char g_3d21cc[];
extern char g_3d21e4[];
extern unsigned char g_3d2218[];
extern unsigned char g_3d2220[];
extern unsigned char g_3d2228[];
extern char g_3d1b88[];
extern UiPart g_3d2160;
extern UiPart g_3d216c;
extern int  FUN_002fd160(int a);
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(int, int);
extern void stage_stopCameraAnim(void);
extern void save_startAutoSaveFlow();
extern void menu_updateItemExit(void *a);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern int menu_stepSelectionHorizontal(int, int);
extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int a, int b);
extern void gfx_drawUiPartZAlpha(void *, int, int, int, int);
extern void gfx_drawUiPartZ(void *, int, int, int);
extern void scene_KeyConfigItemTask();
extern void pause_createItemTask(void (*fn)(void), int v, int a, int b, int c, int d);
extern signed char menu_moveCursorUpDown(signed char, signed char, signed char);
extern void menu_loadGraphics(int, int);
extern void pause_returnToMenuPage(void);
extern void practice_initSettingsMenu(int arg);
extern void pause_setPage(void (*)(void));
extern void pad_resetKeyConfigState(void);
extern int FUN_00128ef8(void);
extern void sys_setMemoryLayout(int);
void scene_OptionMenu(void);
void scene_OptionMenuItemTask(int *obj);
void scene_GameSettings(void);
void scene_GameSettingsItemTask(Task *o);
void scene_GameSettingsCursorTask(int a0);
void scene_KeyConfig(void);
void scene_KeyConfigCursorTask(int a0);
void pause_keyConfigPage(void);
void scene_SoundSettings(void);
void scene_SoundSettingsItemTask(int *obj);
void scene_SoundSettingsCursorTask(int a);
void scene_DisplaySettings(void);
void scene_DisplaySettingsItemTask(S3347c0 *obj);
void scene_DisplaySettingsDrawSignedValue(signed char k, int x, unsigned int y);

/* scene_OptionMenu 0x331760, 896 bytes */
/* desc: Option menu that creates its entry tasks and switches to the chosen settings sub-screen or back to the main menu. */
void scene_OptionMenu(void)
{
    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            if (g_1dde7c8 < 7) {
                menu_createItemTask(scene_OptionMenuItemTask, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 160, 32);
                g_1dde7c8 = g_1dde7c8 + 1;
            }
            if (g_1dde7c8 == 7) {
                menu_createLastItemTask(scene_OptionMenuItemTask, 1, g_1dde7c8, 640, 400, 480);
                g_1dde7c8 = g_1dde7c8 + 1;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        g_1dde7d0 = g_1dde7d0 + 1;
        break;
    case 2:
        g_1dde800 = (signed char)menu_stepSelectionVertical((signed char)g_1dde800, 8);
        g_1dde808 = g_1dde800;
        if (menu_checkButtonWithSound(0x2000, 3)) {
            g_9e9480 = ((g_9bea22 & 0x2000) != 0) ^ 1;
            g_1dde818 = 3;
            if (g_1dde808 == 7) {
                g_1dde818 = 4;
            }
            g_1dde810 = 0;
        } else if (menu_checkButtonWithSound(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        if (g_1dde7d0 < 85) {
            g_1dde7d0 = g_1dde7d0 + 1;
            if (g_1dde7d0 == 85) {
                stage_stopCameraAnim();
            }
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent(g_3d1850[g_1dde808]);
            g_1dde820 = g_3d1e78[g_1dde808];
            g_1dde818 = 0;
            g_1dde800 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_MainMenu);
            g_1dde820 = 0;
            g_1dde818 = 9;
            g_1dde800 = 5;
            g_1dde7f8 = 1;
            if (FUN_002fd160(5)) {
                scene_setCurrentAndNext((int)save_startAutoSaveFlow, (SceneFn)scene_MainMenu);
            } else {
                scene_setCurrent((unsigned int)scene_MainMenu);
            }
        }
        break;
    }
}
/* scene_OptionMenuItemTask 0x331ae0, 448 bytes */
/* desc: Task that draws one entry of the option menu, highlighted when selected. */
void scene_OptionMenuItemTask(int *obj)
{
    SelEnt *e;
    int x, y, w;
    volatile Col *c;

    menu_updateItemExit(obj);
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    w = 192;
    if (e->id == 7) {
        w = 64;
    }
    if (g_1dde800 == e->id) {
        gfx_drawUiPart(g_3d1ae4, x, y);
        c = (volatile Col *)&g_3d1af0;
        gfx_queueUiQuad(x + 32, y - 16, -22477, w, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPart(g_3d1afc, x + 32 + w, y);
        gfx_drawUiPart(g_3d1a60 + e->id * 12, x, y);
        return;
    } else {
        gfx_drawUiPartAlpha(g_3d1ac0, x, y, 160);
        c = (volatile Col *)&g_3d1acc;
        gfx_queueUiQuad(x + 32, y - 16, -22477, w, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartAlpha(g_3d1ad8, x + 32 + w, y, 160);
    }
    gfx_drawUiPart(g_3d1a60 + e->id * 12, x, y);
}
/* scene_GameSettings 0x331CA0, 1344 bytes */
/* desc: Option sub-screen that creates the item and cursor tasks and edits the g_gameOpts values, with reset to defaults. */
void scene_GameSettings(void)
{
    short s;
    int a, n;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 11) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_GameSettingsItemTask, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5: case 6:
                menu_createItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, (g_1dde7c8 - 1) * 32 + 80, 352);
                g_1dde7c8++;
                break;
            case 7:
                menu_createItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, 288, 352);
                g_1dde7c8++;
                break;
            case 8:
                menu_createItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, 336, 352);
                g_1dde7c8++;
                break;
            case 9:
                menu_createLastItemTask(scene_GameSettingsItemTask, 0, g_1dde7c8, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 10:
                menu_createItemTask(scene_GameSettingsItemTask, 1, 10, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            task_create(scene_GameSettingsCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        s = pad_readButtons(2, 0, 0);
        g_1dde808 = (signed char)menu_stepSelectionVertical((signed char)g_1dde808, 12);
        switch (g_1dde808) {
        case 0: GO(arcadeMode) = menu_stepSelectionHorizontal(GO(arcadeMode), 2); break;
        case 1: GO(o1) = menu_stepSelectionHorizontal(GO(o1), 8); break;
        case 2: GO(o2) = menu_stepSelectionHorizontal(GO(o2), 6); break;
        case 3: GO(o4) = menu_stepSelectionHorizontal(GO(o4), 3); break;
        case 4: GO(o3) = menu_stepSelectionHorizontal(GO(o3), 2); break;
        case 5: GO(o5) = menu_stepSelectionHorizontal(GO(o5), 8); break;
        case 6: GO(o6) = menu_stepSelectionHorizontal(GO(o6), 8); break;
        case 7: GO(o7) = menu_stepSelectionHorizontal(GO(o7), 2); break;
        case 8: GO(o8) = menu_stepSelectionHorizontal(GO(o8), 2); break;
        case 9: GO(o9) = menu_stepSelectionHorizontal(GO(o9), 2); break;
        case 10: GO(oA) = menu_stepSelectionHorizontal(GO(oA), 2); break;
        }
        if (s & 1) {
            gameOpts_reset();
            g_1dde7f8 = 0;
            FUN_0014e3f0(294, 0);
        } else if (((s & 0x2000) && g_1dde808 == 11) || (s & 0x4000)) {
            if (s & 0x2000) {
                FUN_0014e3f0(294, 0);
            } else {
                FUN_0014e3f0(318, 0);
            }
            g_1dde818++;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        break;
    case 4:
        scene_setCurrent((int)scene_OptionMenu);
        g_1dde820 = 1;
        g_1dde818 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        break;
    }
}
/* scene_GameSettingsItemTask 0x3321E0, 1568 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Item task of the game settings screen that draws each row's label and current g_gameOpts value. */
void scene_GameSettingsItemTask(Task *o)
{
    UiPart *b = g_3d1b10;
    int x, y, i;
    menu_updateItemExit(o);
    x = ((SEnt *)o->work)->x;
    y = ((SEnt *)o->work)->y;
    switch (((SEnt *)o->work)->type) {
    case 0:
        gfx_drawUiPart(b, x, y);
        break;
    case 1:
        gfx_drawUiPart(&b[66], x - 136, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_arcadeModeLabelParts[g_gameOpts.arcadeMode]], x + 32, y);
        break;
    case 2:
        gfx_drawUiPart(&b[1], x - 136, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e48[g_gameOpts.o1]], x + 32, y);
        break;
    case 3:
        gfx_drawUiPart(&b[2], x - 136, y);
        gfx_drawUiPart(&b[8], x, y);
        switch (g_gameOpts.o2) {
        case 0:
            gfx_drawUiPart(&b[32], x + 32, y);
            break;
        case 1:
            gfx_drawUiPart(&b[31], x + 32, y);
            gfx_drawUiPart(&b[32], x + 112, y);
            break;
        case 2:
            gfx_drawUiPart(&b[34], x + 32, y);
            break;
        case 3:
            gfx_drawUiPart(&b[31], x + 32, y);
            gfx_drawUiPart(&b[33], x + 112, y);
            break;
        case 4:
            gfx_drawUiPart(&b[33], x + 32, y);
            break;
        case 5:
            gfx_drawUiPart(&b[60], x + 32, y);
            break;
        }
        break;
    case 4:
        gfx_drawUiPart(&b[61], x - 192, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e48[g_gameOpts.o4]], x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(&b[67], x - 256, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e80[g_gameOpts.o3]], x + 32, y);
        break;
    case 6: {
        int xm, xp;
        gfx_drawUiPart(&b[3], x - 224, y);
        gfx_drawUiPart(&b[6], xm = x - 32, y);
        gfx_drawUiPart(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o5;
        gfx_drawUiPart(&b[g_3d1e48[i]], xp, y);
        y += 24;
        gfx_drawUiPart(&b[7], xm, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e48[g_gameOpts.o6]], xp, y);
        break;
    }
    case 7: {
        int xm, xp;
        gfx_drawUiPart(&b[4], x - 224, y);
        gfx_drawUiPart(&b[6], xm = x - 32, y);
        gfx_drawUiPart(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o7;
        gfx_drawUiPart(&b[g_3d1e40[i]], xp, y);
        y += 24;
        gfx_drawUiPart(&b[7], xm, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e40[g_gameOpts.o8]], xp, y);
        break;
    }
    case 8: {
        int xm, xp;
        gfx_drawUiPart(&b[5], x - 192, y);
        gfx_drawUiPart(&b[6], xm = x - 32, y);
        gfx_drawUiPart(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o9;
        gfx_drawUiPart(&b[g_3d1e40[i]], xp, y);
        y += 24;
        gfx_drawUiPart(&b[7], xm, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e40[g_gameOpts.oA]], xp, y);
        break;
    }
    case 10: {
        volatile Col *c;
        gfx_drawUiPart(&b[9], x, y);
        gfx_drawUiPartZAlpha(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    }
    case 9:
        gfx_drawUiPart(&b[10], x, y);
        break;
    }
}
#pragma pop
/* scene_GameSettingsCursorTask 0x332800, 384 bytes */
/* desc: Task created by the game settings screen that draws the highlight bar on the selected row. */
void scene_GameSettingsCursorTask(int a0)
{
    volatile Col *c;
    int x = g_3d1e90[g_1dde808][0];
    int y = g_3d1e90[g_1dde808][1];
    if (g_1dde808 == 11) {
        gfx_drawUiPartZ(g_3d1cc0, x, y, -22487);
        c = (volatile Col *)&g_3d1ccc;
        gfx_queueUiQuad(x + 32, y - 16, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d1cd8, x + 96, y, -22487);
    } else {
        gfx_drawUiPartZ(g_3d1e04, x, y, -22487);
        c = (volatile Col *)&g_3d1e10;
        gfx_queueUiQuad(x + 32, y - 16, -22487, 448, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        gfx_drawUiPartZ(g_3d1e1c, x + 480, y, -22487);
    }
    if (g_1dde818 >= 3)
        task_destroy((void *)a0);
}
/* scene_KeyConfig 0x332980, 1440 bytes */
/* desc: Two-player option screen that assigns a function to each of eight buttons per player and toggles vibration. */
void scene_KeyConfig(void)
{
    int e;
    unsigned short m;
    int n;
    unsigned short j;
    unsigned short i;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde7f4 = 0;
        g_1dde7f0[0] = 0;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 13) {
            for (i = 0; i < 2; i++) {
                switch (g_1dde7c8) {
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10:
                    task_create(scene_KeyConfigItemTask, s_404648, 0, 52, 0);
                    if (i == 0) {
                        pause_createItemTask(scene_KeyConfigItemTask, i, g_1dde7c8, -192, (g_1dde7c8 - 1) * 32 + 80, 96);
                    } else {
                        pause_createItemTask(scene_KeyConfigItemTask, i, g_1dde7c8, 640, (g_1dde7c8 - 1) * 32 + 80, 352);
                        g_1dde7c8++;
                    }
                    break;
                }
            }
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_KeyConfigItemTask, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 11:
                menu_createLastItemTask(scene_KeyConfigItemTask, 0, 11, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 12:
                menu_createItemTask(scene_KeyConfigItemTask, 1, 12, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            for (i = 0; i < 2; i++) {
                Task *t = task_create(scene_KeyConfigCursorTask, s_404648, 0, 52, 0);
                ((TData *)t->work)->f1c = i;
            }
        }
        g_1dde7d0++;
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            j = i;
            n = j + 1;
            m = ((unsigned short *)((char *)&g_9bea20 + j * 12))[1];
            g_1dde7f0[j] = (signed char)menu_moveCursorUpDown(g_1dde7f0[j], 10, n);
            if (m & 1) {
                FUN_0014e3f0(294, 0);
                pad_setDefaultKeyConfig(i);
            } else if (g_1dde7f0[j] < 8) {
                {
                    signed char *row = (signed char *)&g_9cb250[j * 9];
                    row[*(int *)((char *)g_1dde7f0 + j * 4)] = menu_moveCursorLeftRight(row[g_1dde7f0[j]], 13, n);
                }
            } else if (g_1dde7f0[j] == 8) {
                if (m & 0xa0) {
                    ((unsigned char *)g_9cb250)[j * 9 + 8] = menu_moveCursorLeftRight(((signed char *)g_9cb250)[j * 9 + 8], 2, n);
                    if (((unsigned char *)g_9cb250)[j * 9 + 8])
                        pad_startVibration(i, 20);
                } else if (m & 0x2000) {
                    FUN_0014e3f0(293, 0);
                    ((unsigned char *)g_9cb250)[j * 9 + 8] ^= 1;
                    if (((unsigned char *)g_9cb250)[j * 9 + 8])
                        pad_startVibration(i, 20);
                }
            }
            e = m & 0x2000;
            if ((e && g_1dde7f0[j] == 9) || (m & 0x4000)) {
                pad_resetKeyConfigState();
                if (e)
                    FUN_0014e3f0(294, 0);
                else
                    FUN_0014e3f0(318, 0);
                g_1dde818 = 3;
            }
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 1;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
/* scene_KeyConfigItemTask 0x332F20, 608 bytes */
/* desc: Item task of the key config screen that draws a row's button, assigned function or vibration setting. */
void scene_KeyConfigItemTask(obj)   /* K&R-style definition: it is passed as a void (*)() item-task callback */
    int *obj;
{
    char *base = g_3d1ef0;
    SelEnt *e;
    int i, y, x, j;
    volatile Col *c;

    menu_updateItemExit(obj);
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    j = e->id;
    switch (j) {
    case 0:
        gfx_drawUiPart(base + 0x120, x, y);
        break;
    case 1:
        if (e->f == 0) {
            gfx_drawUiPart(base + 0x12c, x, y);
        } else {
            gfx_drawUiPart(base + 0x138, x, y);
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        i = j - 2;
        gfx_drawUiPart(base + g_3d20c8[i] * 12, x, y);
        gfx_drawUiPart(base + 0x1a4, x + 32, y);
        i = e->id - 2;
        gfx_drawUiPart(base + (g_9cb250 + e->f * 9)[i] * 12, x + 64, y);
        break;
    case 10:
        gfx_drawUiPart(base + 0xfc, x, y);
        if (g_9cb258[e->f * 9] != 0) {
            gfx_drawUiPart(base + 0x108, x + 128, y);
        } else {
            gfx_drawUiPart(base + 0x114, x + 128, y);
        }
        break;
    case 12:
        gfx_drawUiPart(base + 0x150, x, y);
        gfx_drawUiPartZAlpha(base + 0x180, x, y, -22488, 160);
        c = (volatile Col *)&g_3d207c;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d2088, x + 96, y, -22488, 160);
        break;
    case 11:
        gfx_drawUiPart(base + 0x144, x, y);
        break;
    }
}
/* scene_KeyConfigCursorTask 0x333180, 384 bytes */
/* desc: Per-player task that draws the key config cursor bar on the selected row. */
void scene_KeyConfigCursorTask(int a0)
{
    volatile Col *c;
    int i = ((Obj *)a0)->p->f1c;
    int x = i ? 340 : 84;
    int s = g_1dde7f0[i];
    int y = s * 32 + 111;
    if (s == 9) {
        gfx_drawUiPartZ(g_3d204c, 480, 400, -22487);
        c = (volatile Col *)&g_3d2058;
        gfx_queueUiQuad(512, 384, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d2064, 576, 400, -22487);
    } else {
        gfx_drawUiPartZ(g_3d20a0, x, y, -22487);
        c = (volatile Col *)&g_3d20ac;
        gfx_queueUiQuad(x + 32, y - 16, -22487, 176, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d20b8, x + 208, y, -22487);
    }
    if (g_1dde818 >= 3)
        task_destroy((void *)a0);
}
/* pause_keyConfigPage 0x333300, 1584 bytes */
/* desc: Pause-menu version of the two-player key config screen, reusing its item and cursor tasks. */
void pause_keyConfigPage(void)
{
    unsigned short i;
    unsigned short j;
    int c;
    int t;
    unsigned char *p;
    unsigned short pad;
    Task *r;

    switch (g_1dde818) {
    case 0:
        if (g_gameMode != 8) {
            menu_loadGraphics(0, 5);
        } else {
            menu_loadGraphics(0, 4);
        }
        g_1dde7f4 = 0;
        g_1dde7f0[0] = 0;
        menu_resetItemAnimState();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 13) {
            i = 0;
            do {
                c = g_1dde7c8;
                switch (c) {
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10:
                    if (i == 0) {
                        pause_createItemTask(scene_KeyConfigItemTask, i, c, -192, (c - 1) * 32 + 80, 96);
                    } else {
                        pause_createItemTask(scene_KeyConfigItemTask, i, c, 640, (c - 1) * 32 + 80, 352);
                        g_1dde7c8++;
                    }
                    break;
                }
                i++;
            } while (i < 2);
            switch (g_1dde7c8) {
            case 0:
                pause_createItemTask(scene_KeyConfigItemTask, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 11:
                pause_createLastItemTask(scene_KeyConfigItemTask, 0, 11, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 12:
                pause_createItemTask(scene_KeyConfigItemTask, 1, 12, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if (g_1dde7d0 > 50) {
            i = 0;
            g_1dde818++;
            g_1dde810 = 0;
            do {
                r = task_create(scene_KeyConfigCursorTask, s_404650, 0, 52, 0);
                *(int *)((char *)r->work + 28) = i;
                i++;
            } while (i < 2);
        }
        g_1dde7d0++;
        break;
    case 2:
        i = 0;
        do {
            j = i;
            pad = g_9bea20x[j].b;
            g_1dde7f0[j] = menu_moveCursorUpDown(*(signed char *)&g_1dde7f0[j], 10, j + 1);
            if (pad & 1) {
                FUN_0014e3f0(294, 0);
                pad_setDefaultKeyConfig((unsigned char)i);
            } else if (g_1dde7f0[j] < 8) {
                p = g_9cb250 + j * 9;
                p[g_1dde7f0[j]] = menu_moveCursorLeftRight(p[g_1dde7f0[j]], 13, j + 1);
            } else if (g_1dde7f0[j] == 8) {
                if (pad & 0xa0) {
                    p = g_9cb250 + j * 9 + 8;
                    *p = menu_moveCursorLeftRight(*p, 2, j + 1);
                    if (*p) {
                        pad_startVibration((unsigned char)i, 20);
                    }
                } else if (pad & 0x2000) {
                    FUN_0014e3f0(293, 0);
                    p = g_9cb250 + j * 9;
                    p[8] ^= 1;
                    if (p[8]) {
                        pad_startVibration((unsigned char)i, 20);
                    }
                }
            }
            if ((menu_isButtonPressedNoDir(0x2000, j + 1) && g_1dde7f0[j] == 9) || menu_isButtonPressedNoDir(0x4000, j + 1)) {
                if (menu_isButtonPressedNoDir(0x2000, j + 1) && g_1dde7f0[j] == 9) {
                    FUN_0014e3f0(294, 0);
                } else {
                    FUN_0014e3f0(318, 0);
                }
                pad_resetKeyConfigState();
                menu_resetItemAnimState();
                g_1dde818 = 9;
            }
            i++;
        } while (i < 2);
        break;
    case 9:
        if (g_1dde7d0++ > 30) {
            menu_resetItemAnimState();
            g_1dde800 = 2;
            g_1dde7f8 = 0;
            g_1dde818 = 1;
            if (g_gameMode == 8) {
                practice_initSettingsMenu(1);
                pause_setPage(pause_practiceSettingsPage);
                menu_loadGraphics(0, 3);
                menu_resetItemAnimState();
                g_1dde810 |= 1;
                g_1dde818 = 1;
            } else {
                pause_setPage(pause_returnToMenuPage);
                g_1dde810 |= 1;
            }
        }
        break;
    }
}
/* scene_SoundSettings 0x333930, 1072 bytes */
/* desc: Option sub-screen with a few settings and a track test that plays the chosen BGM number. */
void scene_SoundSettings(void)
{
    short pad;
    int n;
    int y;
    int st;

    st = g_1dde818;
    switch (st) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 8) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_SoundSettingsItemTask, 1, 0, 640, 64, 352);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5:
                menu_createItemTask(scene_SoundSettingsItemTask, 0, g_1dde7c8, -512, (g_1dde7c8 - 1) * 32 + 144, 300);
                g_1dde7c8++;
                break;
            case 6:
                menu_createLastItemTask(scene_SoundSettingsItemTask, 0, 6, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 7:
                menu_createItemTask(scene_SoundSettingsItemTask, 1, 7, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create(scene_SoundSettingsCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        pad = (short)pad_readButtons(2, 0, 0);
        g_1dde808 = (signed char)menu_stepSelectionVertical(*(signed char *)&g_1dde808, 6);
        switch (g_1dde808) {
        case 0:
            g_9cb268 = menu_stepSelectionHorizontal(*(signed char *)&g_9cb268, 2);
            break;
        case 1:
            g_9cb269 = menu_stepSelectionHorizontal(*(signed char *)&g_9cb269, 2);
            break;
        case 2:
            g_9cb26a = menu_stepSelectionHorizontal(*(signed char *)&g_9cb26a, 8);
            break;
        case 3:
            scene_SoundSettingsStepOutput();
            break;
        case 4:
            g_1dde7f8 = (signed char)menu_stepSelectionHorizontal(*(signed char *)&g_1dde7f8, 0x2f);
            if (menu_isButtonPressed(0x2000, 3)) {
                snd_playBgmByListIndex(g_1dde7f8);
            }
            break;
        }
        if (pad & 1) {
            opts_resetSound();
            g_1dde7f8 = 0;
            FUN_0014e3f0(0x126, 0);
        } else if (((pad & 0x2000) && g_1dde808 == 5) || (pad & 0x4000)) {
            if (pad & 0x2000) {
                FUN_0014e3f0(0x126, 0);
            } else {
                FUN_0014e3f0(0x13e, 0);
            }
            slots_resetGlobals();
            g_1dde818++;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 2;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
/* scene_SoundSettingsItemTask 0x333D60, 1040 bytes */
/* desc: Task that draws one row of the sound settings screen with its current value. */
void scene_SoundSettingsItemTask(int *obj)
{
    char *base = (char *)g_3d1b10;
    SelEnt *e;
    int x, y;
    volatile Col *c;

    menu_updateItemExit(obj);
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    switch (e->id) {
    case 0:
        gfx_drawUiPart(base + 504, x, y);
        break;
    case 1:
        gfx_drawUiPart(base + 516, x - 128, y);
        gfx_drawUiPart(base + 96, x, y);
        if (g_9cb268) {
            gfx_drawUiPart(base + 564, x + 32, y);
        } else {
            gfx_drawUiPart(base + 576, x + 32, y);
        }
        break;
    case 2:
        gfx_drawUiPart(base + 588, x - 64, y);
        gfx_drawUiPart(base + 96, x, y);
        if (g_9cb269) {
            gfx_drawUiPart(base + 600, x + 32, y);
        } else {
            gfx_drawUiPart(base + 612, x + 32, y);
        }
        break;
    case 3:
        gfx_drawUiPart(base + 528, x - 160, y);
        gfx_drawUiPart(base + 96, x, y);
        gfx_drawUiPart(base + g_3d1e58[g_9cb26a] * 12, x + 32, y);
        break;
    case 4:
        gfx_drawUiPart(base + 540, x - 128, y);
        gfx_drawUiPart(base + 96, x, y);
        gfx_drawUiPart(base + g_3d1e58[(unsigned char)g_9cb26b] * 12, x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(base + 552, x - 160, y);
        gfx_drawUiPart(base + 96, x, y);
        if (g_1dde7f8 != g_35e068) {
            gfx_drawUiPart(base + g_3d1e58[(g_1dde7f8 + 1) / 10] * 12, x + 32, y);
            gfx_drawUiPart(base + g_3d1e58[(g_1dde7f8 + 1) % 10] * 12, x + 52, y);
        } else {
            gfx_drawUiPart(base + g_3d1e68[(g_1dde7f8 + 1) / 10] * 12, x + 32, y);
            gfx_drawUiPart(base + g_3d1e68[(g_1dde7f8 + 1) % 10] * 12, x + 52, y);
        }
        break;
    case 7:
        gfx_drawUiPart(base + 108, x, y);
        gfx_drawUiPartZAlpha(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    case 6:
        gfx_drawUiPart(base + 120, x, y);
        break;
    }
}
/* scene_SoundSettingsCursorTask 0x334170, 352 bytes */
/* desc: Task that draws the selection cursor of the sound settings screen. */
void scene_SoundSettingsCursorTask(int a)
{
    int y = (g_1dde808 << 5) + 0x90;
    volatile Col *c;
    if (g_1dde808 == 5) {
        gfx_drawUiPartZ(g_3d1cc0, 480, 400, -22487);
        c = (volatile Col *)&g_3d1ccc;
        gfx_queueUiQuad(512, 384, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d1cd8, 576, 400, -22487);
    } else {
        gfx_drawUiPartZ(g_3d1e04, 128, y, -22487);
        c = (volatile Col *)&g_3d1e10;
        gfx_queueUiQuad(160, y - 16, -22487, 320, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        gfx_drawUiPartZ(g_3d1e1c, 480, y, -22487);
    }
    if (g_1dde818 >= 3) {
        task_destroy((void *)a);
    }
}
/* scene_DisplaySettings 0x3342D0, 1264 bytes */
/* desc: Option sub-screen with two signed -24..23 adjustments and several toggles, shown over a randomly loaded preview. */
void scene_DisplaySettings(void)
{
    short s0;
    int t;
    int n;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = 0;
        g_1dde818++;
        sys_setMemoryLayout(1);
        menu_loadCsetData();
        g_menuCtx->f0 = FUN_00128ef8() % 32;
        g_menuCtx->f64 = 0;
        FUN_002041a0();
        FUN_00203ea0(g_menuCtx->f0);
        FUN_00205410();
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 11) {
            switch (g_1dde7c8) {
            case 0:
                menu_createItemTask(scene_DisplaySettingsItemTask, 1, 0, 640, 48, 360);
                g_1dde7c8++;
                break;
            case 1:
                menu_createItemTask(scene_DisplaySettingsItemTask, 1, 1, 640, 96, 344);
                g_1dde7c8++;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                menu_createItemTask(scene_DisplaySettingsItemTask, 0, g_1dde7c8, -352, (g_1dde7c8 - 2) * 32 + 160, 200);
                g_1dde7c8++;
                break;
            case 9:
                menu_createLastItemTask(scene_DisplaySettingsItemTask, 0, 9, -352, 400, 200);
                g_1dde7c8++;
                break;
            case 10:
                menu_createItemTask(scene_DisplaySettingsItemTask, 1, 10, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create(scene_DisplaySettingsCursorTask, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        s0 = pad_readButtons(2, 0, 0);
        g_1dde808 = (signed char)menu_stepSelectionVertical((signed char)g_1dde808, 8);
        switch (g_1dde808) {
        case 0:
            S8(g_9cb280) = menu_stepSelectionHorizontal(S8(g_9cb280), 2);
            break;
        case 1:
            g_1dde7f8 = g_9cb283 + 24;
            t = scene_DisplaySettingsStepValue(g_1dde7f8, 48);
            g_1dde7f8 = t;
            g_9cb283 = t - 24;
            break;
        case 2:
            g_1dde7f8 = g_9cb284 + 24;
            t = scene_DisplaySettingsStepValue(g_1dde7f8, 48);
            g_1dde7f8 = t;
            g_9cb284 = t - 24;
            break;
        case 3:
            S8(g_9cb282) = menu_stepSelectionHorizontal(S8(g_9cb282), 2);
            break;
        case 4:
            S8(g_9cb281) = menu_stepSelectionHorizontal(S8(g_9cb281), 6);
            break;
        case 5:
            S8(g_9cb285) = menu_stepSelectionHorizontal(S8(g_9cb285), 2);
            break;
        case 6:
            S8(g_9cb286) = menu_stepSelectionHorizontal(S8(g_9cb286), 3);
            break;
        }
        if (s0 & 1) {
            opts_resetDisplay();
            FUN_0014e3f0(294, 0);
        }
        if (((s0 & 0x2000) && g_1dde808 == 7) || (s0 & 0x4000)) {
            if (s0 & 0x2000) {
                FUN_0014e3f0(294, 0);
            } else {
                FUN_0014e3f0(318, 0);
            }
            g_1dde818++;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 3;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
/* scene_DisplaySettingsItemTask 0x3347c0, 1104 bytes */
/* desc: Task that draws one row of the display settings screen with its current value. */
void scene_DisplaySettingsItemTask(S3347c0 *obj)
{
    char *b = g_3d20d0;
    int x, y;
    volatile Col *c;
    SelEnt *e;

    menu_updateItemExit(obj);
    e = obj->p;
    x = e->x;
    y = e->y;
    switch (e->id) {
    case 0:
        gfx_drawUiPart(b, x, y);
        break;
    case 1:
        c = (volatile Col *)&g_3d21d8;
        gfx_queueUiQuad(x, y - 16, -22477, 256, 288, c->a, c->b, c->c, c->d, 255, 0, 3);
        if (g_1dde818 == 2) {
            FUN_00203940(464, 380, 1);
            g_menuCtx->in.f8c = 0;
            FUN_002076c0();
        }
        break;
    case 2:
        gfx_drawUiPart(b + 12, x - 96, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(b + 84, x + 32, y);
        gfx_drawUiPart(b + g_3d2218[g_9cb280] * 12, x + 96, y);
        break;
    case 3:
        gfx_drawUiPart(b + 24, x - 160, y);
        gfx_drawUiPart(b + 36, x - 32, y);
        gfx_drawUiPart(b + 168, x, y);
        scene_DisplaySettingsDrawSignedValue(g_9cb283, x + 32, y);
        break;
    case 4:
        gfx_drawUiPart(b + 24, x - 160, y);
        gfx_drawUiPart(b + 48, x - 32, y);
        gfx_drawUiPart(b + 168, x, y);
        scene_DisplaySettingsDrawSignedValue(g_9cb284, x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(b + 60, x - 96, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(b + g_3d2220[g_9cb282] * 12, x + 32, y);
        break;
    case 6:
        gfx_drawUiPart(b + 72, x - 160, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(b + 84, x + 32, y);
        gfx_drawUiPart(&g_3d1b10[g_3d1e48[g_9cb281]], x + 96, y);
        break;
    case 7:
        gfx_drawUiPart(b + 276, x - 160, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(&g_3d1b10[g_3d1e80[g_9cb285]], x + 32, y);
        break;
    case 8:
        gfx_drawUiPart(b + 288, x - 160, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(g_3d20d0 + g_3d2228[g_9cb286] * 12, x + 32, y);
        break;
    case 10:
        gfx_drawUiPart(b + 180, x, y);
        gfx_drawUiPartZAlpha(b + 228, x, y, -22488, 160);
        c = (volatile Col *)&g_3d21c0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 3);
        gfx_drawUiPartZAlpha(g_3d21cc, x + 96, y, -22488, 160);
        break;
    case 9:
        gfx_drawUiPart(g_3d1b88, x, y);
        break;
    }
}
/* the two digits of n, 0x20 and 0x38 right of x */
static inline void drawDigits(int n, int x, int y)
{
    gfx_drawUiPart(&g_3d1b10[g_3d1e58[n / 10]], x + 0x20, y);
    gfx_drawUiPart(&g_3d1b10[g_3d1e58[n % 10]], x + 0x38, y);
}

/* scene_DisplaySettingsDrawSignedValue 0x334C10, 496 bytes */
/* desc: Draws a signed value as a sign part (none for zero) and two digits. */
void scene_DisplaySettingsDrawSignedValue(signed char k, int x, unsigned int y)
{
    if (k == 0) {
        drawDigits(0, x, y);
    } else if (k > 0) {
        gfx_drawUiPart(&g_3d2160, x, y);
        drawDigits(k, x, y);
    } else {
        gfx_drawUiPart(&g_3d216c, x, y);
        drawDigits(-k, x, y);
    }
}
