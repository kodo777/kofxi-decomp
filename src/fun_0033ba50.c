#define file_loadDataSync file_loadDataSync_shared_h
#include "symbols.h"
extern unsigned char g_9e9730;
extern short g_1dde8a8;
extern unsigned char g_1dde888;
extern unsigned short g_3d33f0[];
/* K&R-style, as its definition (0x33C3D0) */
extern char D_3D30B0[];
extern char D_003D3170[];
extern char D_003D317C[];
extern char D_003D31A0[];
extern char D_003D31AC[];
extern char D_003D3260[];
extern char D_003D326C[];
extern char D_003D3278[];
extern char D_003D3284[];
extern char D_003D32D8[];
extern unsigned short g_1dde8a0;
extern int g_1dde8c0;
extern unsigned short D_3D33A8[];
extern unsigned short D_3D3460[];
extern unsigned short D_3D3410[];
extern char D_3D3480[];
extern char D_3D35C0[];
extern char D_3D3158[];
extern char D_3D3164[];
extern char D_3D32E4[];
/* FUN_0033c460 0x33C460, 176 bytes
 * Loop 1 uses the real table g_3d33d0[i] (i = 1..8; shared with practice_updateInputComposer): 83.5%, same code as the
 * old g_3d33d2[i-1] form but the correct table. Tried: locals mask=arg (u16), id=arg (u8) declared first:
 * andi hoisted too early plus an extra andi in loop 2 (worse). u16 param + explicit table pointer t set
 * before p: loop-2 lui order (t, then p) now like target but the andi pair is no longer hoisted (79.8%).
 * Earlier: locals placed after the six stores 65.8%, int locals 71.1%.
 * The code below is the 75.8% int-locals form (closer in structure: nops and andi registers right).
 * The 83.5% form is the same without mask/id: (unsigned char)arg == g_3d33d0[i] and
 * (unsigned short)arg & g_3d33b8[i] (as saved in commit cab6938e7).
 */
#include "practice.h"
extern int g_1dde8b8;
extern int g_1dde860;
extern int g_1dde864;
extern unsigned char g_1dde880;
extern int g_3d2800[];
extern char s_404b90[];
/* its results are tested as short below: that is what the code does */
typedef struct {
    char pad0;
    char b1;
    short h2;
    short h4;
} T33c;
#define G_SEL (*(int *)&g_1dde8e8)
#define G_CUR (*(int *)&g_1dde8f0)
typedef struct { unsigned short x, y; char d[40]; } SelEnt;
extern SelEnt g_404a00[];
extern char g_3d2f90[];
extern char g_3d32fc[];
extern char g_3d3398[];
extern char g_3d3314[];
extern char g_3d3308[];
extern int g_1dde8e0;
extern int g_1dde8b0;
/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#include "scene.h"
#undef file_loadDataSync
extern unsigned char g_9e9740;
extern unsigned short g_1dde898;
extern int g_3d3700[][8];
extern unsigned short g_3d3760[][8];
#define LIST (&g_9e8b10[g_9e9730])
extern unsigned short g_3d33d0[];
#define tbl ((signed char *)&g_1dde890)
#define utbl ((unsigned char *)&g_1dde890)
extern int FUN_0033c3d0();
extern void pause_setPage(void *a);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, unsigned char);
extern void menu_loadGraphics(int, int);
extern void menu_headerTask(void);
extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern signed char menu_moveCursorUpDown(int, int, int);
void *FUN_00127120(void *, void *, unsigned int);
extern void file_loadDataSync(void *name, void *buf);
extern void FUN_001271d0(void *dst, void *src, int n);
void practice_inputPaletteOpenTask(int arg);
void practice_inputPaletteOpenExit(Task *task);
void practice_drawInputSequence(InputList *p, unsigned char flag);
void practice_drawInputIcon(unsigned int a, int b, int c, int d);
void FUN_0033c460(int arg);
void pause_practiceMenuPage(void);
void practice_menuOverlayTask(void *task);
void practice_updateCommandRecord(int k);
void practice_deleteInputAtCursor(void);
void practice_updateInputPalette(void);
void practice_updateInputComposer(void);

/* practice_inputPaletteOpenTask 0x33BA50, 224 bytes */
#pragma push
#pragma opt_common_subs off
/* desc: Task that opens the practice input palette directly: finds the button of the input entry at the cursor and makes the
 * palette the pause page. */
void practice_inputPaletteOpenTask(int arg)
{
    int i;
    int v;
    unsigned short *p;

    /* the list is reached by byte offset: with g_9e8b10[g_9e9730] the data field's +4 moves into the base address */
    v = ((InputList *)((char *)g_9e8b10 + g_9e9730 * 0x4B4))->data[g_1dde8c8];
    i = 0;
    g_1dde8a8 = i;
    if (v != 0 && FUN_0033c3d0(v) == 0) {
        p = g_3d33f0;
        for (; i < 15; i++, p++) {
            if ((v & 0xffff) & *p)
                break;
        }
    }
    g_1dde8a8 = i;
    g_1dde888 = 0;
    pause_setPage((void *)practice_updateInputPalette);
    scene_change((SceneFn)practice_inputPaletteOpenExit, arg);   /* the "scene" argument is the task: scene_change sets its state */
}
#pragma pop
/* practice_inputPaletteOpenExit 0x33BB30, 16 bytes */
/* desc: Last state of the task that opens the practice input palette directly (practice_inputPaletteOpenTask): sets the pause flag and destroys the
 * task. */
void practice_inputPaletteOpenExit(Task *task)
{
    g_9e9738 = 1;
    task_destroy(task);
}
/* practice_drawInputSequence 0x33BB40, 1728 bytes */
static inline void drawBtn(unsigned short i)
{
    int x = D_3D3410[i * 4];
    int y = D_3D3410[i * 4 + 2];
    gfx_drawUiPart(D_3D30B0 + D_3D3460[i] * 12, x, y);
    if (g_1dde818 == 3) {
        menu_drawText((unsigned short)x + 36, (unsigned short)y, D_3D35C0 + i * 32, 0);
    } else {
        menu_drawText((unsigned short)x + 36, (unsigned short)y, D_3D3480 + i * 32, 0);
    }
}
/* desc: Draws the practice input list around the cursor: the current entry with its parts and up to 14 earlier and 15 later
 * entries. */
void practice_drawInputSequence(InputList *p, unsigned char flag)
{
    int a;
    unsigned char pct;
    unsigned short n, x, y;
    unsigned short i, j;
    unsigned int m = (unsigned int)g_9bda70 % 30;
    pct = (m * 255) / 30;

    if (g_1dde888 == 0) {
        g_1dde8a0 = p->data[g_1dde8c8];
    }
    if ((g_1dde8a0 & 0xff) && (g_1dde8a0 & 0x3f00)) {
        gfx_drawUiPart(D_003D3260, 304, 24);
        if (!(flag & 0xff)) {
            FUN_0033c460(g_1dde8a0);
        }
        flag = 1;
    } else if ((g_1dde8a0 & 0xff) != 0) {
        unsigned short v;
        a = g_1dde8a0 & 1;
        if (a && (g_1dde8a0 & 8)) v = 23;
        else if ((g_1dde8a0 & 2) && (g_1dde8a0 & 8)) v = 25;
        else if ((g_1dde8a0 & 2) && (g_1dde8a0 & 4)) v = 27;
        else if (a && (g_1dde8a0 & 4)) v = 29;
        else if (a) v = 22;
        else if (g_1dde8a0 & 8) v = 24;
        else if (g_1dde8a0 & 2) v = 26;
        else if (g_1dde8a0 & 4) v = 28;
        else v = 37;
        gfx_drawUiPart(D_3D30B0 + v * 12, 304, 24);
    } else {
        unsigned short k;
        switch (g_1dde8a0 & 0x3f00) {
        case 0x100: k = 31; goto draw;
        case 0x200: k = 33; goto draw;
        case 0x400: k = 30; goto draw;
        case 0x800: k = 32; goto draw;
        case 0x1000: k = 34; goto draw;
        case 0x2000: k = 35; goto draw;
        default:
            k = 36;
            if (!(flag & 0xff)) {
                FUN_0033c460(g_1dde8a0);
            }
            flag = 1;
        draw:
            gfx_drawUiPart(D_3D30B0 + k * 12, 304, 24);
            break;
        case 0:
            gfx_drawUiPart(D_003D326C, 304, 24);
            break;
        }
    }
    if (flag) {
        gfx_drawUiPart(D_003D31A0, 336, 48);
        practice_drawInputIcon((unsigned char)g_1dde8a0, 352, 48, 1);
        j = 1;
        if (g_1dde888 != 0) {
            i = j;
            do {
                practice_drawInputIcon(g_3d33b8[(&g_1dde890)[i]], j * 16 + 352, 48, 1);
                j++;
                i++;
            } while (i < 6);
        } else {
            i = 0;
            do {
                int t = g_1dde8a0 & D_3D33A8[i];
                if (t) {
                    practice_drawInputIcon(t & 0xffff, j * 16 + 352, 48, 1);
                    j++;
                }
                i++;
            } while (i < 6);
            i = j;
            if (i < 6) {
                do {
                    practice_drawInputIcon(0, j * 16 + 352, 48, 1);
                    j++;
                    i++;
                } while (i < 6);
            }
        }
        gfx_drawUiPart(D_003D31AC, ((j + 1) & 0xffff) * 16 + 336, 48);
    }
    gfx_drawUiPart(D_003D3278, 272, 24);
    gfx_drawUiPart(D_003D3284, 336, 24);
    {
        int c = g_1dde8c8;
        if (c >= 14) n = 14;
        else if (c > 0) n = c;
        else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->data[g_1dde8c8 - 1 - j], 280 - j * 16, 32, 0);
            j++;
        } while (j < n);
    }
    {
        unsigned short t = p->len;
        if (g_1dde8c8 <= t) {
            n = t - g_1dde8c8;
            if (n > 15) n = 15;
        } else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->data[g_1dde8c8 + j + 1], j * 16 + 344, 32, 0);
            j++;
        } while (j < n);
    }
    gfx_drawUiPart(D_003D3170, 16, 32);
    gfx_drawUiPart(D_003D3170, 32, 32);
    gfx_drawUiPart(D_003D317C, 608, 32);
    gfx_drawUiPart(D_003D317C, 592, 32);
    if (g_9e8af0[g_9e9730].state != 3 && g_1dde888 != 0) {
        gfx_drawUiPartAlpha(D_003D32D8, g_1dde8c0 * 16 + 352, 64, pct);
    }
    j = 0;
    do {
        drawBtn(j);
        j++;
    } while (j < 10);
}
/* practice_drawInputIcon 0x33C200, 464 bytes */
/* desc: Draws the UI icon for one input code (direction or button bits) at the given position. */
void practice_drawInputIcon(unsigned int a, int b, int c, int d)
{
    unsigned int lo = a & 0xff;
    unsigned int f = a & 0xffff;
    unsigned int x;
    unsigned short i;
    if (lo != 0 && (f & 0x3f00)) {
        gfx_drawUiPart(D_3D3158, b, c);
        return;
    }
    if (lo != 0) {
        x = f & 1;
        if (x && (f & 8)) i = 1;
        else if ((f & 2) && (f & 8)) i = 3;
        else if ((f & 2) && (f & 4)) i = 5;
        else if (x && (f & 4)) i = 7;
        else if (x) i = 0;
        else {
            if (f & 8) i = 2;
            else if (f & 2) i = 4;
            else if (f & 4) i = 6;
            else i = 15;
        }
        gfx_drawUiPart(D_3D30B0 + i * 12, b, c);
    } else {
        unsigned int m = f & 0x3f00;
        if (m != 0) {
            switch (m) {
            case 0x100: i = 9; break;
            case 0x200: i = 11; break;
            case 0x400: i = 8; break;
            case 0x800: i = 10; break;
            case 0x1000: i = 13; break;
            case 0x2000: i = 12; break;
            default: i = 14; break;
            }
            gfx_drawUiPart(D_3D30B0 + i * 12, b, c);
        } else if (d == 0) {
            gfx_drawUiPart(D_3D3164, b, c);
        } else {
            gfx_drawUiPart(D_3D32E4, b, c);
        }
    }
}
/* FUN_0033c3d0 0x33C3D0, 144 bytes */
/* desc: 1 when the key word has both a low byte and a bit of 0x3F00 set, or a 0x3F00 part other than a single bit 8..12; else 0. */
int FUN_0033c3d0(k)   /* K&R-style definition: its caller (0x33BA50) passes an int unmasked */
    unsigned short k;
{
    if ((k & 0xFF) && (k & 0x3F00)) {
        return 1;
    }
    switch (k & 0x3F00) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
        return 0;
    case 0:
        break;
    default:
        return 1;
    }
    return 0;
}
void FUN_0033c460(int arg)
{
    int i;
    unsigned short *t;
    unsigned short *q;
    unsigned char *p;
    int mask;
    int id;

    g_1dde890 = 0;
    g_1dde891 = 0;
    i = 1;
    t = g_3d33d2;
    mask = arg & 0xffff;
    id = arg & 0xff;
    g_1dde892 = 0;
    g_1dde893 = 0;
    g_1dde894 = 0;
    g_1dde895 = 0;
    for (; i < 9; i++) {
        if (id == *t) {
            g_1dde890 = i;
        }
        t++;
    }
    i = 0;
    q = g_3d33b8;
    p = &g_1dde891;
    for (; i < 7; i++, q++) {
        if (mask & *q) {
            *p++ = i;
        }
    }
}
/* pause_practiceMenuPage 0x33C510, 1200 bytes */
/* desc: Top pause page of practice mode that selects resume, reset, command list, settings or a confirmed quit action. */
void pause_practiceMenuPage(void)
{
    switch (g_1dde818) {
    case 0:
        slots_releaseForPause();
        practice_pauseMenuStub();
        menu_loadGraphics(0, 7);
        menu_resetItemAnimState();
        pause_createOverlayTask();
        practice_clearInputPlayFlags();
        task_create(practice_menuOverlayTask, s_404b90, 0, 0, 0);
        G_CUR = 0;
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!(short)pad_readButtons(g_9e9730, 1, 0x6000)) {
            G_CUR = menu_moveCursorUpDown((signed char)G_CUR, 9, (signed char)(g_9e9730 + 1));
        }
        if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde8b8 = 8;
            G_CUR = 8;
            G_SEL = 0;
            g_1dde818 = 2;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x126, 0);
            g_1dde8b8 = g_3d2800[G_CUR];
            switch (g_1dde8b8) {
            case 0:
                g_1dde8c8 = 0;
                practice_pauseMenuStub();
                practice_clearInputPlayFlags();
                g_1dde818 = 0;
                pause_close();
                break;
            case 1:
                g_1dde8c8 = 0;
                practice_pauseMenuStub();
                practice_clearInputPlayFlags();
                g_1dde818 = 0;
                pause_close();
                break;
            case 3:
                g_1dde860 = 1;
                g_1dde864 = 1;
                g_1dde818 = 3;
                break;
            case 2:
                pause_setPage(pause_openCommandList);
                g_1dde818 = 0;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                g_1dde818 = 2;
                break;
            default:
                break;
            }
            G_SEL = 0;
        }
        break;
    case 2:
        if ((short)pad_readButtons(g_9e9730, 0, 0) & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = !G_SEL;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) && g_1dde818 == 2) {
            FUN_0014e3f0(0x126, 0);
            if (G_SEL == 1) {
                int v = g_1dde8b8;
                switch (v) {
                case 4:
                case 5:
                case 6:
                    practice_updateCommandRecord(v);
                    g_1dde818 = 1;
                    break;
                case 7:
                    practice_updateCommandRecord(7);
                case 8: {
                    T33c *t;
                    g_9bd590 = 0;
                    practice_reopenSettingsMenu();
                    pause_setPage(pause_practiceSettingsPage);
                    g_9e95c0 = 9;
                    g_practice.o0 = g_1dde880;
                    menu_loadGraphics(0, 3);
                    menu_resetItemAnimState();
                    t = task_create(menu_headerTask, s_404b90, 0, 0x34, 0)->work;
                    t->h2 = 0;
                    t->h4 = -64;
                    t->b1 = 0;
                    g_9e95c0 = 0;
                    g_1dde818 = 1;
                    break;
                }
                }
            } else {
                g_1dde818 = 1;
            }
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1))) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 1;
        }
        break;
    case 3:
        practice_updateInputPalette();
        break;
    case 4:
        practice_updateInputComposer();
        break;
    case 9:
        break;
    }
}
/* practice_menuOverlayTask 0x33C9C0, 720 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Task that draws the practice pause menu items, confirm prompt, input palette and input list according to the menu state. */
void practice_menuOverlayTask(void *task)
{
    int i;
    InputList *p;
    int x, y;

    p = &g_9e8b10[g_9e9730];

    if (g_9e9738 == 0 || g_9e95c0 == 0) {
        task_destroy(task);
        return;
    }
    switch (g_1dde818) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        x = g_404a00[g_1dde8f0].x + 180;
        y = g_404a00[g_1dde8f0].y;
        menu_drawText(x, y, g_3d2f90 + (g_1dde8f0 << 5), 0);
        menu_drawYesNoAt(x + 36, y + 18, g_1dde8e8);
        break;
    case 3:
        x = 192;
        y = 128;
        gfx_drawUiPart(g_3d32fc, x, y);
        if (g_1dde8b0 != 0) {
            gfx_drawUiPartAlpha(g_3d3398, 352, x, 160);
        }
        if (g_1dde864 != 0 && (unsigned)g_1dde860 >= 6) {
            gfx_drawUiPart(g_3d3314, 384, y + (g_1dde864 << 5));
        } else {
            gfx_drawUiPart(g_3d3308, x + (g_1dde860 << 5), y + (g_1dde864 << 5));
        }
        break;
    case 4:
        practice_drawInputSequence(p, 1);
        return;
    case 9:
        task_destroy(task);
        break;
    }
    {
        SelEnt *e = g_404a00;
        SelEnt *f = g_404a00;
        i = 0;
        do {
            g_1dde8e0 = g_1dde8f0 != i;
            menu_drawText(f->x, f->y, e->d, g_1dde8f0 != i);
            i++, e++, f++;
        } while (i < 9);
    }
    /* ">" as 5 bytes: the original string is 8-aligned (docs/MWCC-LEARNINGS.md, string literal alignment) */
    menu_drawText(g_404a00[g_1dde8f0].x - 18, g_404a00[g_1dde8f0].y, ">\0\0\0", 0);
    practice_drawInputSequence(p, 0);
}
#pragma pop
/* practice_updateCommandRecord 0x33CC90, 816 bytes */
/* desc: Practice record menu command k for the recording side: 4 removes repeated inputs, 5 clears the recording, 6 loads the saved
 * recordings and plays one, 7 saves the recording into the character's slot, 10 plays the saved one back. */
void practice_updateCommandRecord(int k)
{
    InputList *r = &g_9e8b10[g_9e9730];
    int n = g_9e9730 != 0;
    int c;
    InputList *q;
    c = g_9e8b10[n].chara = g_sides[n].member[g_sides[n].b03].m01;
    switch (k) {
    case 4:
        for (g_1dde8c8 = 0; g_1dde8c8 < r->len;) {
            q = &g_9e8b10[g_9e9730];
            if (q->data[g_1dde8c8]) {
                if (q->data[g_1dde8c8] == q->data[g_1dde8c8 + 1]) {
                    practice_deleteInputAtCursor();
                } else {
                    g_1dde8c8++;
                }
            } else {
                g_1dde8c8++;
            }
        }
        g_1dde8c8 = 0;
        break;
    case 5:
        g_9e8b10[n].len = 0;
        g_9e8b10[n].data[0] = 0;
        g_1dde8c8 = 0;
        break;
    case 6:
        g_1dde8c8 = 0;
        file_loadDataSync("COMMAND.BIN", g_1d509c0);
        {
            unsigned char *p = (unsigned char *)g_1d509c0;
            if (n) {
                p += 0xE612;
            }
            p += c * 0x4B2;
            FUN_00127120((InputSeq *)((unsigned char *)g_9cb290 + n * 0xE612) + c, p, 0x4B2);
        }
        file_loadDataSync("SKILL.DAT", g_1d509c0);
        goto load;
    case 7:
        g_9cb290[n][c].len = g_9e8b10[n].len;
        FUN_00127120(g_9cb290[n][c].data, g_9e8b10[n].data, 0x4B0);
        break;
    case 10:
    load:
        g_9e95c0 = 9;
        practice_clearInputPlayFlags();
        FUN_00127120(g_9e8b10[n].data, g_9cb290[n][c].data, 0x4B0);
        g_9e8b10[n].len = g_9cb290[n][c].len;
        g_9e8b10[n].state = 0;
        g_9e8af0[n].state = 0;
        g_9e8af0[n].pos = 0;
        g_9e8af0[n].rec = &g_9cb290[n][c];
        g_1dde8c8 = 0;
        g_1dde8b0 = 0;
        break;
    case 8:
    case 9:
        break;
    }
    g_9e9740 = 1;
}
/* practice_deleteInputAtCursor 0x33CFC0, 176 bytes */
/* desc: Removes the entry at the cursor from the current side's input list and steps the cursor back. */
void practice_deleteInputAtCursor(void)
{
    InputList *e = &g_9e8b10[g_9e9730];
    if (e->len > 0) {
        e->len--;
        if (e->len >= g_1dde8c8) {
            FUN_001271d0(&e->data[g_1dde8c8], &e->data[g_1dde8c8 + 1], (e->len - g_1dde8c8 + 1) * 2);
        }
    }
    if (g_1dde8c8 > 0) {
        g_1dde8c8--;
    }
}
/* practice_updateInputPalette 0x33D070, 2368 bytes */
/* desc: Practice input editor page that picks icons from a grid and inserts or overwrites them in the input list. */
void practice_updateInputPalette(void)
{
    InputList *e = LIST;
    unsigned short n;
    unsigned short pad = pad_readButtons(g_9e9730, 6, 0);

    g_1dde8a0 = e->data[g_1dde8c8];
    if (g_sides[g_9e9730].memberPtr[g_sides[g_9e9730].b03] == 0) {
        return;
    }
    g_1dde860 = menu_moveCursorLeftRight((signed char)g_1dde860, 8, (signed char)(g_9e9730 + 1));
    g_1dde864 = menu_moveCursorUpDown((signed char)g_1dde864, 3, (signed char)(g_9e9730 + 1));
    if ((pad & 0x20) && g_1dde860 == 7 && g_1dde864 != 0) {
        g_1dde860 = 0;
    } else if ((pad & 0x80) && g_1dde860 == 6 && *(volatile int *)&g_1dde864 != 0) {
        g_1dde860 = 5;
    }

    if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1))) {
        switch (g_3d3700[g_1dde864][g_1dde860]) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
            if (g_1dde8b0 == 0) {
                FUN_0014e3f0(294, 0);
                if (e->len < 599) {
                    e->len++;
                }
                n = e->len - g_1dde8c8;
                if (n) {
                    FUN_001271d0(&LIST->data[g_1dde8c8 + 1], &LIST->data[g_1dde8c8], n * 2);
                }
                e->data[g_1dde8c8] = g_3d3760[g_1dde864][g_1dde860];
                if (g_1dde8c8 < 599) {
                    g_1dde8c8++;
                    if (g_1dde8c8 < 599 && g_1dde8c8 == e->len) {
                        e->data[g_1dde8c8] = 0;
                    }
                }
            } else if (e->len < 600) {
                FUN_0014e3f0(294, 0);
                e->data[g_1dde8c8] = g_3d3760[g_1dde864][g_1dde860];
                if (e->len < 599) {
                    if (g_1dde8c8 == e->len) {
                        e->len++;
                        e->data[e->len] = 0;
                    }
                    g_1dde8c8++;
                }
            }
            break;
        case 15:
        case 16:
            break;
        case 17:
            g_1dde8b0 ^= 1;
            break;
        case 18:
            if (g_1dde8c8 > 0) {
                g_1dde8c8--;
                FUN_0014e3f0(293, 0);
            }
            break;
        case 19:
            if (g_1dde8c8 < e->len) {
                g_1dde8c8++;
                FUN_0014e3f0(293, 0);
            }
            break;
        case 20:
            FUN_0014e3f0(294, 0);
            if (g_1dde8b0 == 0) {
                g_1dde898 = 0;
                g_1dde8a0 = 0;
                FUN_0033c460(0);
            } else {
                g_1dde898 = g_1dde8a0;
                FUN_0033c460(g_1dde8a0);
            }
            g_1dde8c0 = 0;
            g_1dde888 = 1;
            g_1dde818 = 4;
            break;
        case 21:
            g_1dde818 = 1;
            FUN_0014e3f0(294, 0);
            break;
        }
    } else if (pad & 0x2000) {
        switch (g_3d3700[g_1dde864][g_1dde860]) {
        case 16:
            if (e->len > 0 && g_1dde8c8 > 0) {
                FUN_0014e3f0(294, 0);
                if (e->len >= g_1dde8c8) {
                    n = e->len - g_1dde8c8 + 1;
                    FUN_001271d0(&LIST->data[g_1dde8c8 - 1], &LIST->data[g_1dde8c8], n * 2);
                }
                e->len--;
                g_1dde8c8--;
            }
            break;
        case 15:
            if (e->len > 0) {
                FUN_0014e3f0(294, 0);
                e->len--;
                if (e->len >= g_1dde8c8) {
                    n = e->len - g_1dde8c8 + 1;
                    FUN_001271d0(&LIST->data[g_1dde8c8], &LIST->data[g_1dde8c8 + 1], n * 2);
                }
            } else {
                e->data[0] = 0;
            }
            if (e->len < g_1dde8c8) {
                g_1dde8c8--;
            }
            break;
        }
    } else if (pad & 0x200) {
        if (g_1dde8c8 < e->len) {
            g_1dde8c8++;
            FUN_0014e3f0(293, 0);
        }
    } else if (pad & 0x100) {
        if (g_1dde8c8 > 0) {
            g_1dde8c8--;
            FUN_0014e3f0(293, 0);
        }
    } else if (pad & 0x800) {
        if (g_1dde8c8 < e->len) {
            FUN_0014e3f0(293, 0);
            g_1dde8c8 += 15;
            if (e->len < g_1dde8c8) {
                g_1dde8c8 = e->len;
            }
        }
    } else if (pad & 0x400) {
        if (g_1dde8c8 > 0) {
            FUN_0014e3f0(293, 0);
            g_1dde8c8 -= 15;
            if (g_1dde8c8 < 0) {
                g_1dde8c8 = 0;
            }
        }
    } else if (pad & 0x4000) {
        if (e->len > 0) {
            FUN_0014e3f0(294, 0);
            e->len--;
            if (e->len >= g_1dde8c8) {
                n = e->len - g_1dde8c8 + 1;
                FUN_001271d0(&LIST->data[g_1dde8c8], &LIST->data[g_1dde8c8 + 1], n * 2);
            }
        } else {
            e->data[0] = 0;
        }
        if (e->len < g_1dde8c8) {
            g_1dde8c8--;
        }
    } else if (menu_isButtonPressedNoDir(0x1000, (signed char)(g_9e9730 + 1))) {
        g_1dde8b0 ^= 1;
    } else if (menu_isButtonPressedNoDir(0x8000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(294, 0);
        if (g_1dde8b0 == 0) {
            g_1dde898 = 0;
            g_1dde8a0 = 0;
            FUN_0033c460(0);
        } else {
            g_1dde898 = g_1dde8a0;
            FUN_0033c460(g_1dde8a0);
        }
        g_1dde8c0 = 0;
        g_1dde888 = 1;
        g_1dde818 = 4;
    } else if (menu_isButtonPressedNoDir(8, (signed char)(g_9e9730 + 1))) {
        g_1dde818 = 1;
    }
}
/* practice_updateInputComposer 0x33D9B0, 1008 bytes */
/* desc: Practice input editor page that composes one direction and button entry and writes it into the input list. */
void practice_updateInputComposer(void)
{
    InputList *e = &g_9e8b10[g_9e9730];
    unsigned short s0 = pad_readButtons(g_9e9730, 2, 0);
    unsigned short i;
    int n;
    unsigned char t;

    g_1dde8c0 = (signed char)menu_moveCursorLeftRight((signed char)g_1dde8c0, 6, (signed char)(g_9e9730 + 1));
    if (s0 & 0x50) {
        FUN_0014e3f0(0x125, 0);
        if (g_1dde8c0 == 0) {
            tbl[g_1dde8c0] = menu_moveCursorUpDown(tbl[g_1dde8c0], 9, (signed char)(g_9e9730 + 1));
        } else {
            tbl[g_1dde8c0] = menu_moveCursorUpDown(tbl[g_1dde8c0], 7, (signed char)(g_9e9730 + 1));
        }
    } else if (menu_isButtonPressedNoDir(0xa000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(0x126, 0);
        g_1dde888 = 0;
        g_1dde818 = 3;
        g_1dde8a0 = g_3d33d0[g_1dde890];
        for (i = 1; i < 7; i++) {
            if ((t = utbl[i]) != 0) {
                g_1dde8a0 |= g_3d33b8[t];
            }
        }
        if (g_1dde8b0 == 0) {
            if (e->len < 599) {
                e->len++;
            }
            if ((n = (unsigned short)(e->len - g_1dde8c8)) != 0) {
                InputList *p = &g_9e8b10[g_9e9730];
                FUN_001271d0(&p->data[g_1dde8c8 + 1], &p->data[g_1dde8c8], (unsigned short)n * 2);
            }
            e->data[g_1dde8c8] = g_1dde8a0;
            if (g_1dde8c8 < 599) {
                g_1dde8c8++;
                if (g_1dde8c8 < 599 && g_1dde8c8 == e->len) {
                    e->data[g_1dde8c8] = 0;
                }
            }
        } else {
            e->data[g_1dde8c8] = g_1dde8a0;
            if (e->len < 599 && g_1dde8c8 == e->len) {
                e->len++;
                e->data[e->len] = 0;
            }
        }
        return;
    } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(0x13e, 0);
        g_1dde888 = 0;
        g_1dde818 = 3;
        return;
    }
    g_1dde8a0 = g_3d33d0[g_1dde890];
    for (i = 1; i < 7; i++) {
        if ((t = utbl[i]) != 0) {
            g_1dde8a0 |= g_3d33b8[t];
        }
    }
}
