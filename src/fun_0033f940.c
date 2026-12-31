#include "symbols.h"
extern void scene_GalleryDrawPageIndicator(int, int, int, int);

typedef struct XfEnt {
    signed char type;
    signed char state;
    short x;
    short y;
    short pad6;
    int pad8;
    int dir;
    int pad10;
    int speed;
    int limit;
    int pad1c;
    int pad20;
    int pad24;
    int pad28;
    int notify;
} XfEnt;

extern unsigned char g_3d3e90[];
extern char g_3d3c68[];
extern char g_3d38b4[];
extern int g_3d3ec8[];
extern int g_3d3ed8[];
extern int g_3d3ea8[];
extern int g_3d3eb8[];
extern unsigned int g_3d3ef8[];
extern unsigned char g_3d3f08[];
extern void task_destroy(void *);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartSizedZAlpha(void *, int, int, int, int, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, int);
extern void gfx_drawUiPartSized(void *, int, int, int, int);
extern void gfx_drawUiPartSizedAlpha(void *, int, int, int, int, int);

/* desc: Slides a gallery menu item in, holds and slides it out, drawing its panel, thumbnails and cursor. */
void scene_GalleryListItemTask(void **self)
{
    XfEnt *p;
    int x, y;
    int col;
    int n, k, idx;
    char *b;

    col = scene_GalleryPulseValue(127, ((unsigned)g_9bda70 % 120 * 255) / 120 & 0xff, 224) & 0xff;
    p = (XfEnt *)self[4];
    x = p->x;
    y = p->y;
    switch (p->state) {
    case 0:
        if (p->dir == 0) {
            int sp = p->speed;
            int lim = p->limit;
            x += sp;
            if (x >= lim) {
                p->state++;
                x = lim;
                if (p->notify)
                    g_1dde810 |= 2;
            }
        } else {
            int lim;
            x -= p->speed;
            lim = p->limit;
            if (x <= lim) {
                p->state++;
                x = lim;
                if (p->notify)
                    g_1dde810 |= 2;
            }
        }
        break;
    case 1:
        switch (p->type) {
        case 0:
        case 7:
        case 8:
            if (g_1dde818 >= 9)
                p->state++;
            break;
        case 1: case 2: case 3: case 4: case 5: case 6:
            if (g_1dde818 >= 9)
                p->state++;
            else if (g_1dde818 == 3)
                p->state++;
            break;
        }
        break;
    case 2:
        if (p->dir == 0) {
            x -= 48;
            if (x < -287) {
                if (p->notify)
                    g_1dde810 |= 2;
                task_destroy(self);
                return;
            }
        } else {
            x += 48;
            if (x > 640) {
                if (p->notify)
                    g_1dde810 |= 2;
                task_destroy(self);
                goto out;
            }
        }
        break;
    default:
        break;
    }
    p->x = x;
    b = g_3d3830;
    p->y = y;
    if (g_1ddea78 == 2) {
        switch (p->type) {
        case 0:
            idx = g_1dde820 - 15;
            gfx_drawUiPart(b + g_3d3e90[idx] * 12, x, y);
            scene_GalleryDrawPageIndicator(*(unsigned char *)&g_1ddea64, g_3d3f08[g_1ddea78], x + 168, y);
            break;
        case 1:
        case 3:
            n = p->type - 1;
            k = n * 3;
            if (g_1ddea64 * 9 + n * 3 > g_3d3ef8[g_1ddea78])
                break;
            if (n == g_1ddea68 / 3 && !g_1ddea7c)
                gfx_drawUiPartSized(b +540, x + 32, y, 640, 64);
            else
                gfx_drawUiPartSizedAlpha(b +528, x + 32, y, 640, 64, 160);
            scene_GalleryDrawThumbSlot(x, y, k);
            scene_GalleryDrawThumbSlot(x + 184, y, k + 1);
            scene_GalleryDrawThumbSlot(x + 368, y, k + 2);
            gfx_drawUiPartSized(b +120, x + 32, y, 640, 64);
            if (n == g_1ddea68 / 3 && !g_1ddea7c)
                gfx_drawUiPartAlpha(g_3d3c68, x + g_3d3ec8[g_1ddea68 % 3], y, col);
            break;
        case 2:
            n = p->type - 1;
            k = n * 3;
            if (g_1ddea64 * 9 + n * 3 > g_3d3ef8[g_1ddea78])
                break;
            if (n == g_1ddea68 / 3 && !g_1ddea7c)
                gfx_drawUiPartSized(b + 540, x - 640, y, 608, 64);
            else
                gfx_drawUiPartSizedAlpha(b + 528, x - 640, y, 608, 64, 160);
            scene_GalleryDrawThumbSlot(x - 496, y, k);
            scene_GalleryDrawThumbSlot(x - 312, y, k + 1);
            scene_GalleryDrawThumbSlot(x - 128, y, k + 2);
            gfx_drawUiPartSized(b + 120, x - 640, y, 608, 64);
            if (n == g_1ddea68 / 3 && !g_1ddea7c)
                gfx_drawUiPartAlpha(g_3d3c68, x - g_3d3ed8[g_1ddea68 % 3], y, col);
            break;
        case 4: case 5: case 6:
            break;
        case 7:
            gfx_drawUiPart(b +156, x, y);
            gfx_drawUiPart(b +168, x + 64, y);
            gfx_drawUiPart(b +180, x + 128, y);
            gfx_drawUiPart(b +192, x + 192, y);
            gfx_drawUiPart(b +204, x + 256, y);
            break;
        case 8:
            if (g_1ddea7c) {
                gfx_drawUiPart(b +84, x, y);
                gfx_drawUiPartSizedZAlpha(b +96, x + 32, y, -22477, 64, 32, 255);
                gfx_drawUiPart(b +108, x + 96, y);
            } else {
                gfx_drawUiPartAlpha(b +48, x, y, 160);
                gfx_drawUiPartSizedZAlpha(b +60, x + 32, y, -22477, 64, 32, 160);
                gfx_drawUiPartAlpha(b +72, x + 96, y, 160);
            }
            gfx_drawUiPart(b +36, x, y);
            break;
        }
    } else {
        switch (p->type) {
        case 0:
            idx = g_1dde820 - 15;
            gfx_drawUiPart(b + g_3d3e90[idx] * 12, x, y);
            scene_GalleryDrawPageIndicator(*(unsigned char *)&g_1ddea64, g_3d3f08[g_1ddea78], x + 168, y);
            break;
        case 1: case 2: case 3: case 4: case 5: case 6:
            n = p->type - 1;
            k = n * 3;
            if (g_1ddea64 * 18 + n * 3 > g_3d3ef8[g_1ddea78])
                break;
            if (n & 1) {
                if (n == g_1ddea68 / 3)
                    gfx_drawUiPartSized(b +540, x + 32, y, 256, 64);
                else
                    gfx_drawUiPartSizedAlpha(b +528, x + 32, y, 256, 64, 160);
                scene_GalleryDrawThumbSlot(x, y, k);
                scene_GalleryDrawThumbSlot(x + 88, y, k + 1);
                scene_GalleryDrawThumbSlot(x + 176, y, k + 2);
                gfx_drawUiPartSized(b +120, x + 32, y, 256, 64);
                if (n == g_1ddea68 / 3 && !g_1ddea7c)
                    gfx_drawUiPartAlpha(g_3d38b4, x + g_3d3ea8[g_1ddea68 % 3], y, col);
            } else {
                if (n == g_1ddea68 / 3)
                    gfx_drawUiPartSized(b +540, x, y, 256, 64);
                else
                    gfx_drawUiPartSizedAlpha(b +528, x, y, 256, 64, 160);
                scene_GalleryDrawThumbSlot(x + 56, y, k);
                scene_GalleryDrawThumbSlot(x + 144, y, k + 1);
                scene_GalleryDrawThumbSlot(x + 232, y, k + 2);
                gfx_drawUiPartSized(b +120, x, y, 264, 64);
                if (n == g_1ddea68 / 3 && !g_1ddea7c)
                    gfx_drawUiPartAlpha(g_3d38b4, x + g_3d3eb8[g_1ddea68 % 3], y, col);
            }
            break;
        case 7:
            gfx_drawUiPart(b +156, x, y);
            gfx_drawUiPart(b +168, x + 64, y);
            gfx_drawUiPart(b +180, x + 128, y);
            gfx_drawUiPart(b +192, x + 192, y);
            gfx_drawUiPart(b +204, x + 256, y);
            break;
        case 8:
            if (g_1ddea7c) {
                gfx_drawUiPart(b +84, x, y);
                gfx_drawUiPartSizedZAlpha(b +96, x + 32, y, -22477, 64, 32, 255);
                gfx_drawUiPart(b +108, x + 96, y);
            } else {
                gfx_drawUiPartAlpha(b +48, x, y, 160);
                gfx_drawUiPartSizedZAlpha(b +60, x + 32, y, -22477, 64, 32, 160);
                gfx_drawUiPartAlpha(b +72, x + 96, y, 160);
            }
            gfx_drawUiPart(b +36, x, y);
            break;
        }
    }
out:
    return;
}
