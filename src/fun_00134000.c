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
extern unsigned short g_415980[];

extern void gfx_drawSpriteList(char *s, char *buf, int n, float x, float y, float z);
extern void gfx_addSpriteEntry(EL *l, unsigned short a1, short a2, short a3, float f0,
                         unsigned short t0, unsigned short t1, short t2, short t3,
                         unsigned short p0, unsigned short p1, unsigned char p2,
                         float f1, float f2,
                         unsigned short p3, unsigned short p4,
                         int p5, int p6, int p7, int p8);

#define U (idx < 41 ? idx : idx - 1)
#define DRAW(PX, PY, PF, PP) \
    gfx_addSpriteEntry(&l, 0, PX, PY, PF, U % 18 * 56, U / 18 * 56 + 616, 56, 56, \
                 PP, 0, 0, 1.0f, 1.0f, 1024, 1024, -1, -1, -1, -1)

/* scene_CharaSelectPickedTeamTask 0x134000, 1632 bytes */
/* desc: per-side task drawing up to three picked members from g_415980 */
void scene_CharaSelectPickedTeamTask(int *arg)
{
    char buf[584];
    EL l;
    St *s;
    int k;
    unsigned short idx;

    s = *(St **)((char *)arg + 0x10);
    k = s->kind;
    l.ents = buf;
    l.count = 0;
    switch (k) {
    case 0:
        idx = g_415980[k * 3];
        if (idx != 255) {
            DRAW(260, 91, 0.0f, 1);
        }
        if (g_settings.playStyle != 1 && g_settings.playStyle != 3) {
            idx = g_415980[k * 3 + 1];
            if (idx != 255) {
                DRAW(260, 148, 0.01f, 1);
            }
            idx = g_415980[k * 3 + 2];
            if (idx != 255) {
                DRAW(260, 204, 0.02f, 1);
            }
        }
        break;
    case 1:
        idx = g_415980[k * 3];
        if (idx != 255) {
            DRAW(325, 91, 0.0f, 0);
        }
        if (g_settings.playStyle != 1 && g_settings.playStyle != 3) {
            idx = g_415980[k * 3 + 1];
            if (idx != 255) {
                DRAW(325, 148, 0.01f, 0);
            }
            idx = g_415980[k * 3 + 2];
            if (idx != 255) {
                DRAW(325, 204, 0.02f, 0);
            }
        }
        break;
    }
    gfx_drawSpriteList(s_35d840, buf, l.count, s->x, s->y, s->z);
}
