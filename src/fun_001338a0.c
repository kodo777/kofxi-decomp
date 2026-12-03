#include "symbols.h"

typedef struct {
    int count;
    char *ents;
} EL;

typedef struct {
    int kind;
    short x, y;
    float z;
} St;

extern char s_35d840[];
extern unsigned char g_4159a0[];
extern unsigned char g_415998[];

extern void gfx_drawSpriteList(char *s, char *buf, int n, float x, float y, float z);
extern void gfx_addSpriteEntry(EL *l, unsigned short a1, short a2, short a3, float f0,
                         unsigned short t0, unsigned short t1, short t2, short t3,
                         unsigned short p0, unsigned short p1, unsigned char p2,
                         float f1, float f2,
                         unsigned short p3, unsigned short p4,
                         int p5, int p6, int p7, int p8);

#define CALL(X, T0, T1) \
    gfx_addSpriteEntry(&l, 0, X, 328, 0.0f, T0, T1, 136, 24, 0, 0, 0, 1.0f, 1.0f, 1024, 1024, -1, -1, -1, -1)

#define BODY(X) \
    switch (st) { \
    case 0: \
        if (idx == 14) { \
            switch (g_settings.b07) { \
            case 0: \
                CALL(X, (idx % 7) * 136, (idx / 7) * 24 + 392); \
                break; \
            default: \
            case 1: \
            case 2: \
                CALL(X, 0, 784); \
                break; \
            } \
        } else if (idx >= 41) { \
            CALL(X, (idx - 41) * 136, 784); \
        } else { \
            CALL(X, (idx % 7) * 136, (idx / 7) * 24 + 392); \
        } \
        break; \
    case 1: \
        CALL(X, 816, 512); \
        break; \
    case 2: \
        CALL(X, 680, 512); \
        break; \
    }

/* scene_CharaSelectSideSpriteListTask 0x1338A0, 1888 bytes */
/* desc: Per-side task created by the character select director that builds and draws a sprite list. */
void scene_CharaSelectSideSpriteListTask(int *arg)
{
    char buf[104];
    EL l;
    St *s;
    int kind;
    unsigned char idx, st;

    l.ents = buf;
    l.count = 0;
    s = *(St **)((char *)arg + 0x10);
    kind = s->kind;
    idx = g_4159a0[kind];
    if (idx != 255) {
        st = g_415998[kind];
        switch (kind) {
        case 0:
            BODY(54)
            break;
        case 1:
            BODY(484)
            break;
        }
    }
    gfx_drawSpriteList(s_35d840, buf, l.count, s->x, s->y, s->z);
}
