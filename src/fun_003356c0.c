/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_92ed50 g_92ed50_shared_h
#define g_92edf0 g_92edf0_shared_h
#define g_92ee90 g_92ee90_shared_h
#define g_92ec50 g_92ec50_shared_h
#define g_92ecd0 g_92ecd0_shared_h
#define scene_RecordsDrawInitials scene_RecordsDrawInitials_shared_h
#include "symbols.h"
#include "task.h"
#undef g_92ed50
#undef g_92edf0
#undef g_92ee90
#undef g_92ec50
#undef g_92ecd0
#undef scene_RecordsDrawInitials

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
/* a records row with a 4-byte score, 16 bytes: three character ids, initials, score */
typedef struct {
    unsigned short chara[3];
    signed char initials[6];
    int score;
} Row16_3356c0;
/* a records row with a 2-byte value, 12 bytes */
typedef struct {
    unsigned short chara[3];
    signed char initials[4];
    unsigned short value;
} Row12_3356c0;
extern Row16_3356c0 g_92ed50[];
extern Row16_3356c0 g_92edf0[];
extern Row16_3356c0 g_92ee90[];
extern UiPart3356c0 g_3d2290[];
extern UiPart3356c0 g_3d22e4;
extern UiPart3356c0 g_3d22f0;
extern UiPart3356c0 g_3d22fc;
extern Row12_3356c0 g_92ec50[];
extern Row12_3356c0 g_92ecd0[];
extern unsigned char g_3d2630[];
void gfx_drawUiPart(UiPart3356c0 *, int, int);
void gfx_drawUiPartZ(UiPart3356c0 *, int, int, int);
void gfx_drawUiPartSized(UiPart3356c0 *, int, int, unsigned int, int);
void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
void menu_updateItemExit(void *);
void scene_RecordsDrawInitials(int, int, signed char *);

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
            Row16_3356c0 *p = g_92ee90 + n;
            scene_RecordsDrawCharaIcon(x, y, p->chara[0]);
            scene_RecordsDrawCharaIcon(x + 0x28, y, p->chara[1]);
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[2]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->score);
        } break;
        case 10: {
            Row16_3356c0 *p;
            p = n + g_92edf0;
            scene_RecordsDrawCharaIcon(x, y, p->chara[0]);
            scene_RecordsDrawCharaIcon(x + 0x28, y, p->chara[1]);
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[2]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->score);
        } break;
        case 9: {
            Row12_3356c0 *p;
            p = g_92ecd0 + n;
            scene_RecordsDrawCharaIcon(x, y, p->chara[0]);
            scene_RecordsDrawCharaIcon(x + 0x28, y, p->chara[1]);
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[2]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            gfx_drawUiPart(b + 75, x2, y + 0x22);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->value);
        } break;
        case 11: {
            Row16_3356c0 *p = g_92ed50 + n;
            scene_RecordsDrawCharaIcon(x + 0x50, y, p->chara[0]);
            scene_RecordsDrawInitials(x + 0xD8, y + 0x10, p->initials);
            scene_RecordsDrawScore(x + 0x88, y + 0x20, p->score);
        } break;
        case 12: {
            Row12_3356c0 *p;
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
