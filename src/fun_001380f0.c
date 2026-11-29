#include "symbols.h"

typedef struct {
    int kind;
    int base;
    int cur;
    int prev;
    int sel;
    int slot;
    int pad18;
    int alpha;
    int fade;
    int cnt;
    short x, y;
    float z;
} St;

typedef struct {
    int count;
    char *ents;
} EL;

extern char s_35d838[];

extern void gfx_drawSpriteList(char *s, char *buf, int n, float x, float y, float z);
extern void gfx_addSpriteEntry(EL *l, unsigned short a, short b, short c, float f0,
                         short d, short e, short f, short g,
                         unsigned short s0, unsigned short s8, unsigned char s10,
                         float f1, float f2,
                         unsigned short s18, unsigned short s20,
                         int i28, int i30, int i38, int i40);

#define CALLA(D, E) \
    gfx_addSpriteEntry(&l, 0, 0, 0, 0.0f, D, E, 144, 144, 0, 0, 0, 1.0f, 1.0f, 1024, 1024, -1, -1, -1, -1)

#define CALLB(B, C, F0, D, E, F, G, K) \
    gfx_addSpriteEntry(&l, 0, B, C, F0, D, E, F, G, 0, 0, 0, 1.0f, 1.0f, 1024, 1024, K, K, K, K)

#define CALLC(S0) \
    gfx_addSpriteEntry(&l, (unsigned short)(s->base + s->kind * 3 + 1), 8, 8, 0.0f, 0, 0, 128, 128, S0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1)

/* scene_LeaderSelectMemberTask 0x1380F0, 2912 bytes */
/* desc: per-member task drawing leader select sprites with highlight and fade */
void scene_LeaderSelectMemberTask(int *arg)
{
    char buf[960];
    EL l;
    St *s;

    l.ents = buf;
    l.count = 0;
    s = *(St **)((char *)arg + 0x10);
    switch (s->slot) {
    case 0: CALLA(0, 208); break;
    case 1: CALLA(152, 208); break;
    case 2: CALLA(304, 208); break;
    case 3: CALLA(456, 208); break;
    case 4: CALLA(608, 208); break;
    case 5: CALLA(760, 208); break;
    }
    switch (s->cur) {
    case 0: CALLA(0, 360); break;
    case 1: CALLA(152, 360); break;
    case 2: CALLA(304, 360); break;
    case 3: CALLA(456, 360); break;
    case 4: CALLA(608, 360); break;
    case 5: CALLA(760, 360); break;
    case 6:
        if (s->prev != s->cur)
            s->cnt = 1;
        if (s->cnt % 2 != 0) {
            CALLA(0, 360);
        } else if (s->kind != 0) {
            CALLA(304, 360);
        } else {
            CALLA(152, 360);
        }
        s->cnt = s->cnt + 1;
        break;
    }
    switch (s->kind) {
    case 0:
    case 2:
        CALLC(1);
        break;
    case 1:
    case 3:
        CALLC(0);
        break;
    }
    switch (s->sel) {
    case 0:
        CALLB(0, 0, 1.0f, 0, 512, 144, 144, 0x4cffffff);
        CALLB(43, 41, 2.0f, 272, 152, 56, 56, -1);
        break;
    case 1:
        CALLB(0, 0, 1.0f, 0, 512, 144, 144, 0x4cffffff);
        CALLB(42, 41, 2.0f, 336, 152, 64, 56, -1);
        break;
    case 2:
        CALLB(0, 0, 1.0f, 0, 512, 144, 144, 0x4cffffff);
        CALLB(43, 41, 2.0f, 408, 152, 64, 56, -1);
        break;
    }
    switch (s->fade) {
    case 0:
        gfx_addSpriteEntry(&l, 0, 0, 0, 0.0f, 0, 360, 144, 144, 0, 0, 0, 1.0f, 1.0f, 1024, 1024,
                     (s->alpha << 24) | 0xffffff, (s->alpha << 24) | 0xffffff,
                     (s->alpha << 24) | 0xffffff, (s->alpha << 24) | 0xffffff);
        s->alpha -= 18;
        if (s->alpha < 0) {
            s->alpha = 255;
            s->fade = -1;
        }
        break;
    }
    gfx_drawSpriteList(s_35d838, buf, l.count, s->x, s->y, s->z);
    s->prev = s->cur;
}
