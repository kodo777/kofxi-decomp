#include "symbols.h"
#include "task.h"
/* a UI part: a rectangle of the UI texture (12 bytes) */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    signed char pad09[3];
} UiPart3356c0;
/* the records item's work area */
typedef struct {
    signed char id;             /* 0x00 0 = title, 1..10 = row */
    signed char b01;
    short x;                    /* 0x02 */
    short y;                    /* 0x04 */
    signed char pad06[2];
    unsigned int i08;
    int i0c;
    int i10;
    int i14;
    int i18;
} Item3356c0;
extern UiPart3356c0 g_3d2290[];
extern UiPart3356c0 g_3d22e4;
extern UiPart3356c0 g_3d22f0;
extern UiPart3356c0 g_3d22fc;
extern unsigned char g_3d2630[];
#pragma divbyzerocheck on
#include "divcheck.h"
extern char s_3d2620[];
void gfx_drawUiPart(UiPart3356c0 *, int, int);
void gfx_drawUiPartZ(UiPart3356c0 *, int, int, int);
void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
void menu_updateItemExit(void *);
extern void gfx_drawUiPartSized(void *, int, int, int, int);
void scene_RecordsItemTask(Task *t);
void scene_RecordsDrawInitials(int x, int y, char *s);
void scene_RecordsDrawScore(int x, int y, int value);

/* scene_RecordsItemTask 0x3356C0, 1120 bytes */
/* desc: Task that draws one item of a ranking table screen: the title, an entry with character icons, initials and score, or the
 * bottom item. */
void scene_RecordsItemTask(Task *t)
{
    int x;
    int y;
    int x2;
    int n;
    int i;
    UiPart3356c0 *b;
    menu_updateItemExit(t);
    x = ((Item3356c0 *)t->work)->x;
    b = g_3d2290;
    y = ((Item3356c0 *)t->work)->y;
    switch (((Item3356c0 *)t->work)->id) {
    case 0:
        if (9 == g_1dde820) {
            gfx_drawUiPart(b, x, y);
            gfx_drawUiPart(&b[2], x + 0x88, y);
        } else {
            i = g_1dde820 - 8;
            gfx_drawUiPart(b + g_3d2630[i], x, y);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        n = (i = ((Item3356c0 *)t->work)->id - 1);
        if (!(n >= 5)) {
            gfx_drawUiPart(b + 14, x, y);
            gfx_drawUiPartSized(&b[14], x + 0x20, y, 0xE0, 0x40);
            gfx_drawUiPart(b + 15, x + 0x100, y);
        } else {
            gfx_drawUiPart(b + 13, x, y);
            gfx_drawUiPartSized(&b[14], x + 0x20, y, 0xE0, 0x40);
            gfx_drawUiPart(&b[14], x + 0x100, y);
        }
        x2 = x + 0x88;
        gfx_drawUiPart(&b[n + 0x41], x2, y + 0x10);
        switch (g_1dde820) {
        case 8: {
            RankRow *p = g_92ee90 + n;
            scene_RecordsDrawCharaIcon(x, y, p->chara[0]);
            scene_RecordsDrawCharaIcon(x + 0x28, y, p->chara[1]);
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[2]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->score);
        } break;
        case 10: {
            RankRow *p;
            p = n + g_92edf0;
            scene_RecordsDrawCharaIcon(x, y, p->chara[0]);
            scene_RecordsDrawCharaIcon(x + 0x28, y, p->chara[1]);
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[2]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->score);
        } break;
        case 9: {
            RankRowShort *p;
            p = g_92ecd0 + n;
            scene_RecordsDrawCharaIcon(x, y, p->chara[0]);
            scene_RecordsDrawCharaIcon(x + 0x28, y, p->chara[1]);
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[2]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            gfx_drawUiPart(b + 75, x2, y + 0x22);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->value);
        } break;
        case 11: {
            RankRow *p = g_92ed50 + n;
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[0]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->score);
        } break;
        case 12: {
            RankRowShort *p;
            p = &n[g_92ec50];
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[0]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            gfx_drawUiPart(b + 75, x2, y + 0x22);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->value);
        } break;
        }
        break;
    case 11:
        gfx_drawUiPart(&b[16], x, y);
        gfx_drawUiPartZ(&g_3d22e4, x, y, -0x57D7);
        gfx_queueUiQuad(x + 0x20, y - 16, -0x57D7, 0x40, 0x20, ((UiPart3356c0 *)(int)&g_3d22f0)->x,
                      ((UiPart3356c0 *)(int)&g_3d22f0)->y, ((UiPart3356c0 *)(int)&g_3d22f0)->w,
                      ((UiPart3356c0 *)(int)&g_3d22f0)->h, 0xFF, 0, 3);
        gfx_drawUiPartZ(&g_3d22fc, x + 0x60, y, -0x57D7);
        break;
    }
}
static inline int glyphU(int c)
{
    c -= 32;
    return (c % 16) * 16;
}

static inline int glyphV(int c)
{
    c -= 32;
    return (c / 16) * 16 + 320;
}

/* scene_RecordsDrawInitials 0x335B20, 208 bytes */
/* desc: Draws three glyphs of a ranking entry's name string. */
void scene_RecordsDrawInitials(int x, int y, char *s)
{
    int i;
    int yy = y - 16;
    for (i = 0; i < 3; i++) {
        gfx_queueUiQuad(x, yy, -22477, 16, 16, glyphU(*s), glyphV(*s), 16, 16, 255, 0, 3);
        s++;
        x += 16;
    }
}
/* scene_RecordsDrawScore 0x335BF0, 336 bytes */
/* desc: Draws a ranking entry's number as up to eight digits without leading zeros. */
void scene_RecordsDrawScore(int x, int y, int value)
{
    int d;
    int i;
    int div;
    int started;
    int ty;

    gfx_drawUiPartSized(s_3d2620, x, y, 128, 16);
    ty = y - 14;
    started = 0;
    div = 10000000;
    for (i = 0; i < 8; i++) {
        d = value / div;
        value = value % div;
        div = div / 10;
        if (d != 0 || (d == 0 && started != 0)) {
            gfx_queueUiQuad(x, ty, -22477, 16, 16, (d % 16) * 16, (d / 16) * 16 + 336, 16, 16, 255, 0, 3);
            started = 1;
        }
        x += 16;
    }
}
