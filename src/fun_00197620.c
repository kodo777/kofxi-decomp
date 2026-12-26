/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9b4528 g_9b4528_shared_h
#include "symbols.h"
#include "actor.h"
#include "camera.h"
#undef g_9b4528

extern void sxClearMenuSetHighScore(void (*func)(void));
extern void sxConfigMenuSetGameSetting(int (*func)(void));
extern void sxTestMenuSetIoTest(int (*func)(void));
typedef struct {
    unsigned char b00;
    unsigned char lvl;
    char unk2;
    unsigned char b03;
    unsigned int id;
    Actor *att;
    unsigned char kind;
    char unk13[3];
} Hit197620;
typedef struct {
    short x;
    short y;
    unsigned char lvl;
    unsigned char b05;
    unsigned char b06;
    unsigned char w;
    unsigned char h;
    char unk9;
} Box197620;
short FUN_00197620(Actor *a, Actor *b, short d);
typedef struct {
    unsigned int left;
    unsigned int right;
} Atedge197620;
extern Atedge197620 g_9b4528;

/* FUN_00197620 0x197620, 656 bytes */
/* desc: Which way actor a is from actor b: their x at box 6 (scaled, mirrored by flipFlags bit 2); d or -d when they differ,
 * otherwise decided by facing and the id side bits against the stage centre; 0 when nothing decides. */
short FUN_00197620(Actor *a, Actor *b, short d)
{
    unsigned char fa;
    unsigned char fb;
    short xa;
    short xb;
    int dir;
    short r;
    Actor *p;
    unsigned int q;

    r = 0;
    if (a->flipFlags & 2) {
        xa = ((Box197620 *)((char *)a + 0x314))[6].x * a->scaleX + a->posX;
    } else {
        xa = a->posX - ((Box197620 *)((char *)a + 0x314))[6].x * a->scaleX;
    }
    if (b->flipFlags & 2) {
        xb = ((Box197620 *)((char *)b + 0x314))[6].x * b->scaleX + b->posX;
    } else {
        xb = b->posX - ((Box197620 *)((char *)b + 0x314))[6].x * b->scaleX;
    }
    if (xa < xb) {
        return -d;
    }
    if (xa > xb) {
        return d;
    }
    fa = a->flipFlags & 2;
    fb = b->flipFlags & 2;
    if (fa ^ fb) {
        if (fa & 2) {
            return -d;
        }
        return d;
    }
    if (((a->id & 12) >> 2) == 0) {
        p = a;
    } else {
        p = b;
    }
    dir = 2;
    r = d;
    q = g_9b4528.right;
    if (p->posX < (g_cam.viewRight - g_cam.viewLeft) / 2) {
        dir = 0;
        r = -d;
        q = g_9b4528.left;
    }
    if ((p->flipFlags ^ dir) & 2) {
        r = -r;
    }
    if (((a->id & 12) >> 2) == ((q & 12) >> 2)) {
        d = r;
    } else {
        d = -r;
    }
    return d;
}
