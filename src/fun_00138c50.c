#include "symbols.h"

typedef struct {
    int count;
    char *ents;
} EL;

typedef struct {
    unsigned char kind;
    signed char sub;
    short pad;
    short x, y;
    float z;
} St;

extern char s_35d838[];

extern void gfx_drawSpriteList(char *s, char *buf, int n, float x, float y, float z);
extern void gfx_addSpriteEntry(EL *l, unsigned short a1, short a2, short a3, float f0,
                         unsigned short t0, unsigned short t1, short t2, short t3,
                         unsigned short p0, unsigned short p1, unsigned char p2,
                         float f1, float f2,
                         unsigned short p3, unsigned short p4,
                         int p5, int p6, int p7, int p8);

#define CALL(A2, A3, T0, T1, T2) \
    gfx_addSpriteEntry(&l, 0, A2, A3, 0.0f, T0, T1, T2, 24, 0, 0, 0, 1.0f, 1.0f, 1024, 1024, -1, -1, -1, -1)

/* scene_LeaderSelectSideSpritesTask 0x138C50, 2032 bytes */
/* desc: per-side task made by the leader select director; builds a sprite list chosen by side and sub-state and draws it */
void scene_LeaderSelectSideSpritesTask(int *arg)
{
    char buf[960];
    EL l;
    St *s;

    l.ents = buf;
    l.count = 0;
    s = *(St **)((char *)arg + 0x10);
    switch (s->kind) {
    case 0:
        switch (s->sub) {
        case 0: CALL(0, 47, 528, 96, 168); break;
        case 1: CALL(0, 120, 528, 128, 120); break;
        case 2: CALL(0, 353, 528, 160, 176); break;
        case 3:
            CALL(0, 47, 576, 0, 168);
            CALL(0, 120, 544, 32, 120);
            CALL(0, 353, 528, 64, 176);
            break;
        case 4:
            CALL(0, 47, 576, 0, 168);
            CALL(0, 353, 528, 64, 176);
            break;
        case 5:
            CALL(0, 120, 544, 32, 120);
            break;
        }
        break;
    case 1:
        switch (s->sub) {
        case 0: CALL(472, 47, 704, 96, 168); break;
        case 1: CALL(520, 120, 656, 128, 120); break;
        case 2: CALL(464, 353, 712, 160, 176); break;
        case 3:
            CALL(472, 47, 752, 0, 168);
            CALL(520, 120, 672, 32, 120);
            CALL(464, 353, 712, 64, 176);
            break;
        case 4:
            CALL(472, 47, 752, 0, 168);
            CALL(464, 353, 712, 64, 176);
            break;
        case 5:
            CALL(520, 120, 672, 32, 120);
            break;
        }
    }
    gfx_drawSpriteList(s_35d838, buf, l.count, s->x, s->y, s->z);
}
