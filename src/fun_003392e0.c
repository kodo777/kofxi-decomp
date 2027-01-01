#include "symbols.h"
extern char s_3d2730[];
extern char s_3d273c[];
extern char s_3d2748[];
extern char s_3d2754[];
extern char s_3d2760[];
extern char s_3d276c[];
extern int g_3d2830[];
extern int g_3d2834[];
/* NON-MATCHING best attempt: best 84.2%: base hoisted before a while loop with char c fixes the branch shape (was 82.3%).
   Remaining: target hoists y-16 into s0 (5 saved regs, x s4,y s3,s s2,base s1); ours recomputes y-16 in the loop (4 regs).
   Earlier tries: int/char c, yy temp, do-while, inline base, if/else vs ternary base.
   Parked tier 2026-11-26: glyphU/glyphV inline helpers (as in matched sibling 0x335B20) fix the loop body -> 93.2%.
   Left: yy = y-16 coalesces into y's reg (target keeps y in s3, yy in s0 = 5 regs); base ternary gives bnezl, target bnez.
   no_branch_likely on and opt_common_subs off both made it worse. */
/* K&R-style, as its definition (0x339D30) */
extern char s_404b90[];
#define G_SEL (*(int *)&g_1dde8e8)
#define G_SEL (*(int *)&g_1dde8e8)
#define G_SEL (*(int *)&g_1dde8e8)
extern unsigned short g_3d2640[];
extern unsigned short g_3d264c[];
extern void gfx_drawUiPartSizedZAlpha(char *, int, int, int, int, int, int);
extern int FUN_0012a0f8(char *);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void pause_drawPracticeConfirm();
extern void gfx_drawUiPart(unsigned short *, int, int);
void practice_drawSettingsCursor(void);
void practice_drawCenteredText(int x, int y, char *s);
void menu_drawText(int x, int y, char *str, int kind);
void menu_drawTextCentered(int x, int y, char *s, int flag);
void practice_initSettingsMenu(int arg);
void practice_reopenSettingsMenu(void);
void pause_practiceSettingsConfirmCharaSelect(int arg0);
void pause_practiceSettingsConfirmMainMenu(int arg0);
void menu_drawYesNoAt(int a, int b, int c);

/* practice_drawSettingsCursor 0x3392E0, 480 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Draws the highlight bar behind the selected row of the practice settings menu. */
void practice_drawSettingsCursor(void)
{
    int i, p;
    int x = g_3d2830[g_1dde8f0 * 2];
    register int y = g_3d2834[g_1dde8f0 * 2];
    if (g_1dde8f0 == 0) {
        gfx_drawUiPartSizedZAlpha(s_3d2730, x, y, -22487, 32, 32, 255);
        gfx_drawUiPartSizedZAlpha(s_3d273c, x + 32, y, -22487, 128, 32, 255);
        gfx_drawUiPartSizedZAlpha(s_3d2748, x + 160, y, -22487, 32, 32, 255);
    } else if (g_1dde8f0 == 14) {
            y -= 24;
            gfx_drawUiPartSizedZAlpha(s_3d2730, x, y, -22487, 32, 32, 255);
            gfx_drawUiPartSizedZAlpha(s_3d273c, x + 32, y, -22487, 128, 32, 255);
            gfx_drawUiPartSizedZAlpha(s_3d2748, x + 160, y, -22487, 32, 32, 255);
        } else {
            y -= 24;
            gfx_drawUiPartSizedZAlpha(s_3d2754, x, y, -22487, 32, 32, 255);
            i = 0;
            p = x + 32;
            do {
                gfx_drawUiPartSizedZAlpha(s_3d2760, p, y, -22487, 32, 32, 255);
                i++;
                p += 32;
            } while (i < 16);
            gfx_drawUiPartSizedZAlpha(s_3d276c, x + 544, y, -22487, 32, 32, 255);
    }
}
#pragma pop
static inline int conv(int c)
{
    if (c == ' ') {
        return -1;
    } else if (c == '?') {
        return 45;
    } else if (c == '!') {
        return 44;
    } else if (c == ',') {
        return 10;
    } else if (c == '.') {
        return 11;
    } else if (c == '+') {
        return 12;
    } else if (c == '-') {
        return 13;
    } else if (c >= 'A' && c < 'O') {
        return c - 49;
    } else if (c >= 'O' && c < '[') {
        return c - 47;
    } else if (c >= '0' && c < ':') {
        c -= 48;
    }
    return c;
}

static inline int drawChar(int x, int y, int c)
{
    if (c != -1) {
        gfx_queueUiQuad(x, y,-22477, 16, 32, (c % 16) * 16, (c / 16) * 32 + 416, 16, 32, 255, 0, 1);
        return x + 16;
    }
    return x + 16;
}

#pragma push
#pragma opt_propagation off
/* practice_drawCenteredText 0x3394C0, 560 bytes */
/* desc: Draws a string centred on x with the 16x32 font of the practice settings page. */
void practice_drawCenteredText(int x, int y, char *s)
{
  int n;
  int c;
  n = FUN_0012a0f8(s);
 do { } while (0);
  x -= (n / 2) * 16;
  if (n % 2)
  {
    x -= 8;
  }
  if (*s)
  {
    y -= 16;
    do
    {
      c = (c = conv(*s));
      x = drawChar(x, (0, y), c);
      s++;
    }
    while (*s);
  }
}
#pragma pop
#pragma push
#pragma opt_dead_assignments off
static inline void drawGlyphI(int x, int y, int ch, int base)
{
    int c;
    c = (char)ch;
    gfx_queueUiQuad(x, y, -22477, 16, 16, ((c - 32) % 16) * 16, base + ((c - 32) / 16) * 16, 16, 16, 255, 0, 1);
}

static inline void drawGlyph(int x, int y, char ch, int base)
{
    drawGlyphI(x, y, ch, base);
}

/* menu_drawText 0x3396F0, 256 bytes */
/* desc: Draws a string with the 16x16 menu font from a start position, the kind argument picking one of three font variants. */
void menu_drawText(int x, int y, char *str, int kind)
{
    int base;
    int yy;

    base = 384;
    if ((char)kind == 0) {
        base = 320;
    } else if ((char)kind == 2) {
        base = 448;
    }
    if (*str != 0) {
        yy = y - 16;
        do {
            drawGlyph(x, yy, *str, base);
            str++;
            x += 16;
        } while (*str != 0);
    }
}
#pragma pop
static inline int glyphU(int c)
{
    c -= 32;
    return (c % 16) * 16;
}

static inline int glyphV(int c, int base)
{
    c -= 32;
    return (c / 16) * 16 + base;
}

/* menu_drawTextCentered 0x3397F0, 320 bytes */
/* desc: Draws a string centred on x with the 16x16 menu font, the flag picking one of two font variants. */
void menu_drawTextCentered(int x, int y, char *s, int flag)
{
    int len;
    int base;
    int yy;
    char c;
    len = FUN_0012a0f8(s);
    x -= (len / 2) * 16;
    if (len % 2 != 0) {
        x -= 8;
    }
    base = 384;
    if ((char)flag == 0) {
        base = 320;
    }
    if ((c = *s) != 0) {
        yy = y - 16;
        do {
            gfx_queueUiQuad(x, yy, -1, 16, 16, glyphU(c), glyphV(c, base), 16, 16, 255, 0, 1);
            s++;
            x += 16;
        } while ((c = *s) != 0);
    }
}
/* practice_initSettingsMenu 0x339930, 272 bytes */
#pragma push
#pragma opt_common_subs off
/* desc: Sets the practice settings cursor and menu state, saving a copy of the options when opened from the start. */
void practice_initSettingsMenu(int arg)
{
    if (arg != 0) {
        g_1dde8f0 = 12;
        g_1dde818 = 0;
    } else {
        g_1dde868 = g_practice.o0;
        g_1dde869 = g_practice.o1;
        g_1dde86a = g_practice.o2;
        g_1dde86b = g_practice.o3;
        g_1dde86c = g_practice.o4;
        g_1dde86d = g_practice.o5;
        g_1dde86e = g_practice.o6;
        g_1dde86f = g_practice.o7;
        g_1dde870 = g_practice.o8;
        g_1dde871 = g_practice.o9;
        g_1dde872 = g_practice.oA;
        g_1dde8f0 = 0;
        g_1dde818 = 0;
    }
    practice_clearInputPlayFlags();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    g_9e95c0 = 0;
}
#pragma pop
/* fun_00339a40 0x339A40, 80 bytes */
/* desc: Sets the practice settings cursor to row 11 and resets the menu state and input lists when returning to settings from the
 * practice pause menu. */
void practice_reopenSettingsMenu(void)
{
    g_1dde8f0 = 11;
    g_1dde818 = 0;
    practice_clearInputPlayFlags();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    g_9e95c0 = 0;
}
/* pause_practiceSettingsConfirmCharaSelect 0x339A90, 336 bytes */
/* desc: Yes/no confirmation state that on yes leaves practice through the mode setup scene, otherwise returns to the settings
 * task. */
void pause_practiceSettingsConfirmCharaSelect(int arg0)
{
    int v;
    if (g_practice.o0 == 1) {
        v = pad_readButtons(2, 2, 0) & 0xffff;
    } else {
        v = pad_readButtons(g_9e9748, 0, 0) & 0xffff;
    }
    if (v & 0x2000) {
        if (G_SEL == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_change(pause_practiceSettingsTask, arg0);
        } else {
            FUN_0014e3f0(0x126, 0);
            slots_resetGlobals();
            task_create(menu_closeBarsTask, s_404b90, 0, 0, 0);
            task_destroy((void *)arg0);
            g_1dde818 = 4;
        }
    } else if (v & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        scene_change(pause_practiceSettingsTask, arg0);
    } else if (v & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = !(G_SEL != 0);
    }
    practice_drawSettingsCursor();
    pause_drawPracticeConfirm(0);
}
/* pause_practiceSettingsConfirmMainMenu 0x339BE0, 336 bytes */
/* desc: Yes/no confirmation state that on yes leaves practice for the main menu, otherwise returns to the settings task. */
void pause_practiceSettingsConfirmMainMenu(int arg0)
{
    int v;
    if (g_practice.o0 == 1) {
        v = pad_readButtons(2, 2, 0) & 0xffff;
    } else {
        v = pad_readButtons(g_9e9748, 0, 0) & 0xffff;
    }
    if (v & 0x2000) {
        if (G_SEL == 0) {
            FUN_0014e3f0(0x13e, 0);
            scene_change(pause_practiceSettingsTask, arg0);
        } else {
            FUN_0014e3f0(0x126, 0);
            task_create(menu_closeBarsTask, s_404b90, 0, 0, 0);
            task_destroy((void *)arg0);
            g_1dde818 = 5;
        }
    } else if (v & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        scene_change(pause_practiceSettingsTask, arg0);
    } else if (v & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = !(G_SEL != 0);
    }
    practice_drawSettingsCursor();
    pause_drawPracticeConfirm(1);
}
/* desc: Draws the practice settings confirmation graphic or YES/NO text according to the current choice. */
void pause_drawPracticeConfirm(a, b, c)   /* K&R-style definition: its callers pass only a (b and c are scratch) */
    int a;
    int b;
    int c;
{
    switch (a) {
    case 0:
        b = g_3d2830[g_1dde8f0 * 2] + 0x120;
        c = g_3d2834[g_1dde8f0 * 2] - 0x18;
        goto tail;
    case 1:
        b = g_3d2830[g_1dde8f0 * 2] - 0x60;
        c = g_3d2834[g_1dde8f0 * 2] - 0x18;
        goto tail;
    case 2:
        if (G_SEL != 0) {
            menu_drawText(0xF8, 0xDC, s_404d68, 0);
            menu_drawText(0x10A, 0xDC, s_404d70, 1);
        } else {
            menu_drawText(0xF8, 0xDC, s_404d78, 1);
            menu_drawText(0x10A, 0xDC, s_404d80, 0);
        }
        return;
    default:
    tail:
        if (G_SEL != 0) {
            gfx_drawUiPart(g_3d2640, b, c);
        } else {
            gfx_drawUiPart(g_3d264c, b, c);
        }
    }
}
/* desc: Draws the YES and NO strings at the given position with the arrow on the selected choice. */
void menu_drawYesNoAt(int a, int b, int c) {
    if (c != 0) {
        menu_drawText(a, b, s_404d68, 0);
        menu_drawText(a + 0x48, b, s_404d70, 1);
    } else {
        menu_drawText(a, b, s_404d78, 1);
        menu_drawText(a + 0x48, b, s_404d80, 0);
    }
}
