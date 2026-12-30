/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dde818 g_1dde818_shared_h
#define g_1dde820 g_1dde820_shared_h
#define g_1dde810 g_1dde810_shared_h
#define g_gameMode g_gameMode_shared_h
#define task_destroy task_destroy_shared_h
#define scene_ChallengeSelectDrawHeader FUN_00352ee0_shared_h
#include "symbols.h"
#undef g_1dde818
#undef g_1dde820
#undef g_1dde810
#undef g_gameMode
#undef task_destroy
#undef scene_ChallengeSelectDrawHeader

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    char p[3];
} R330970;
typedef struct {
    char id;
    char st;
    short x;
    short y;
} W330970;
typedef struct {
    char a[16];
    W330970 *w;
} K330970;
extern unsigned char g_1dde818;
extern unsigned char g_1dde820;
extern unsigned char g_1dde810;
extern R330970 s_3d189c;
extern R330970 s_3d18e4;
extern R330970 s_3d18a8;
extern R330970 s_3d18b4;
extern R330970 s_3d18c0;
extern R330970 s_3d18d8;
extern R330970 s_3d18cc;
extern unsigned char g_gameMode;
void task_destroy(void *);
void gfx_drawUiPartZ(R330970 *, int, int, int);
void scene_ChallengeSelectDrawHeader(int, unsigned int);

/* menu_headerTask 0x330970, 976 bytes */
/* desc: Task that slides the menu header down from the top, draws the title of the current menu screen and slides it out again. */
void menu_headerTask(K330970 *t)
{
    W330970 *w = t->w;
    short x = w->x;
    short y = w->y;

    switch (w->st) {
    case 0:
        if (g_1dde818 == 1) {
            y += 6;
            if (y >= 0x10) {
                y = 0x10;
                g_1dde810 |= 1;
                w->st++;
            }
        }
        break;
    case 1:
        if (g_gameMode == 8) {
            switch (g_1dde818) {
            case 3:
            case 4:
            case 5:
            case 7:
                w->st++;
                break;
            }
        } else {
            switch (g_1dde820) {
            case 15:
            case 16:
            case 17:
            case 18:
                if (g_1dde818 >= 9) {
                    w->st++;
                }
                break;
            case 19:
                if (g_1dde818 == 9) {
                    w->st++;
                } else if (g_1dde818 >= 10) {
                    task_destroy(t);
                    return;
                }
                break;
            default:
                if (g_1dde818 >= 3) {
                    w->st++;
                }
                break;
            }
        }
        break;
    case 2:
        y -= 6;
        if (y < -0x3F) {
            g_1dde810 |= 1;
            task_destroy(t);
            return;
        }
        break;
    }
    w->x = x;
    w->y = y;
    gfx_drawUiPartZ(&s_3d189c, w->x, y, -0x57B9);
    if (g_gameMode == 8) {
        gfx_drawUiPartZ(&s_3d189c, w->x, y, -0x57B9);
        gfx_drawUiPartZ(&s_3d18e4, x + 0x40, y, -0x57B9);
        gfx_drawUiPartZ(&s_3d18a8, x + 0x120, y, -0x57B9);
    } else if (g_gameMode == 7) {
        scene_ChallengeSelectDrawHeader(x, y);
    } else {
        gfx_drawUiPartZ(&s_3d189c, w->x, y, -0x57B9);
        switch (g_1dde820) {
        case 0:
            gfx_drawUiPartZ(&s_3d18b4, x + 0x40, y, -0x57B9);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 13:
            gfx_drawUiPartZ(&s_3d18c0, x + 0x40, y, -0x57B9);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            gfx_drawUiPartZ(&s_3d18d8, x + 0x40, y, -0x57B9);
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            gfx_drawUiPartZ(&s_3d18cc, x + 0x40, y, -0x57B9);
            break;
        }
        gfx_drawUiPartZ(&s_3d18a8, x + 0x120, y, -0x57B9);
    }
}
