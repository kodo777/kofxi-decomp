#include "symbols.h"

typedef struct {
    unsigned char a, b, c, d, e, f;
    unsigned short g, h, i, j, k;
} S160750;

/* desc: Resets one sprite layer record to its default values. */
void actor_resetSpriteLayer(S160750 *p) {
    p->a = 0;
    p->b = 0;
    p->c = 255;
    p->d = 255;
    p->e = 255;
    p->f = 255;
    p->g = 0;
    p->h = 0;
    p->i = 0;
    p->j = 0;
    p->k = 0;
}
