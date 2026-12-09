#include "symbols.h"

typedef struct {
    int count;
    char *ents;
} EL;

typedef struct {
    int kind;
    int cnt;
    short x, y;
    float z;
} St;

extern char s_35d840[];
extern char *g_415608;
extern unsigned char g_4159a0[];

extern void gfx_bindTextureStub(char *s, int n);
extern void gfx_setSpriteSlotPalette(int a, char *b);
extern void gfx_drawSpriteList(char *s, char *buf, int n, float x, float y, float z);
extern void gfx_addSpriteEntryEx(EL *l, short a1, short a2, short a3, float f0,
                         short t0, short t1, short t2, short t3,
                         unsigned short p0, unsigned short p1, unsigned char p2,
                         float f1, float f2,
                         unsigned short p3, unsigned short p4,
                         int p5, int p6, int p7, int p8,
                         short p9, short p10, short p11,
                         short p12, short p13, short p14, int p15);
extern void gfx_addSpriteEntry(EL *l, unsigned short a1, short a2, short a3, float f0,
                         short t0, short t1, short t2, short t3,
                         unsigned short p0, unsigned short p1, unsigned char p2,
                         float f1, float f2,
                         unsigned short p3, unsigned short p4,
                         int p5, int p6, int p7, int p8);

/* scene_CharaSelectPortraitTask 0x1334A0, 1024 bytes */
/* desc: per-side task drawing a scrolling background and the portrait of the chara under the cursor */
void scene_CharaSelectPortraitTask(int *arg)
{
    char buf[200];
    EL l;
    St *s;
    int kind;
    unsigned char idx;
    int t;
    int c;

    l.ents = buf;
    l.count = 0;
    s = *(St **)((char *)arg + 0x10);
    kind = s->kind;
    c = s->cnt + 1;
    s->cnt = c;
    s->cnt = c % 360;
    idx = g_4159a0[kind];
    if (idx != 255) {
        t = (idx & 0x3f) + 7;
        gfx_bindTextureStub(s_35d840, 360);
        if (idx >= 41) {
            gfx_setSpriteSlotPalette(t - 1, g_415608 + ((idx - 1) << 9));
        } else {
            gfx_setSpriteSlotPalette(t, g_415608 + (idx << 9));
        }
    }
    switch (kind) {
    case 0:
        gfx_addSpriteEntryEx(&l, 0, -75, -15, 0.0f, 9, 1, 366, 366, 0, 0, 0, 1.0f, 1.0f,
                     1024, 1024, -1, -1, -1, -1, 183, 183, 0, 0, 0, s->cnt, 8192);
        if (idx != 255) {
            if (idx >= 41) {
                gfx_addSpriteEntry(&l, t - 1, -19, 40, 0.0f, 0, 0, 256, 256, 1, 0, 0, 1.0f, 1.0f,
                             256, 256, -1, -1, -1, -1);
            } else {
                gfx_addSpriteEntry(&l, t, -19, 40, 0.0f, 0, 0, 256, 256, 1, 0, 0, 1.0f, 1.0f,
                             256, 256, -1, -1, -1, -1);
            }
        }
        break;
    case 1:
        gfx_addSpriteEntryEx(&l, 0, 348, -15, 0.0f, 385, 1, 366, 366, 0, 0, 0, 1.0f, 1.0f,
                     1024, 1024, -1, -1, -1, -1, 183, 183, 0, 0, 0, 360 - s->cnt, 8192);
        if (idx != 255) {
            if (idx >= 41) {
                gfx_addSpriteEntry(&l, t - 1, 404, 40, 0.0f, 0, 0, 256, 256, 0, 0, 0, 1.0f, 1.0f,
                             256, 256, -1, -1, -1, -1);
            } else {
                gfx_addSpriteEntry(&l, t, 404, 40, 0.0f, 0, 0, 256, 256, 0, 0, 0, 1.0f, 1.0f,
                             256, 256, -1, -1, -1, -1);
            }
        }
        break;
    }
    gfx_drawSpriteList(s_35d840, buf, l.count, s->x, s->y, s->z);
}
