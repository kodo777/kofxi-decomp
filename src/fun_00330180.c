#include "symbols.h"

typedef struct {
    short pad0;
    short x;
    int pad4;
    int pad8;
    int dir;
} Scroll;

/* desc: Slides a menu item off the left or right edge and flags completion. */
int menu_slideItemOut(Scroll *s) {
    if (s->dir == 0) {
        s->x -= 48;
        if (s->x < -287) {
            s->x = -288;
            g_1dde810 |= 2;
            return 1;
        }
    } else {
        s->x += 48;
        if (s->x > 640) {
            g_1dde810 |= 2;
            s->x = 640;
            return 1;
        }
    }
    return 0;
}
