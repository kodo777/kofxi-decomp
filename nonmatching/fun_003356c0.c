/* NON-MATCHING best attempt: best 97.3%: s2 declared after x,y and assigned before switch; trying to reuse s2 for later x+136 call args (all or with assignment moved back inside case) drops to 90.6-92.6%; original placement 96.0. */
/* NON-MATCHING best attempt: best 97.3% (was 96.0%): declare int s2 after x,y and compute s2 = x + 136 before base/switch; size matches target 1116 bytes, fixes coloring/layout; remaining inner-call argument/delay-slot and insn ordering differences. */
/* NON-MATCHING best attempt: best 96.0% (saved attempt kept). 2026-12-15: (a) int s2 declared AFTER x,y and s2 used in every inner call: register colouring becomes exactly the target (x=s4, y=s3, s2=s2, frame 128), 92.9%: the only diff left is that every inner 'move aN,s2' lands in the jal delay slot (target: in argument order, a later arg in the slot) - CW defers plain register-variable arguments to just before the jal, so the target's inner arg was an expression at lowering time that became move s2 later. (b) x+136u everywhere (macro): CSE into s2 does happen with int x (no sign extensions, 92.9%) but the move is still deferred, same as (a). (c) unsigned s2 variable: same 92.9%. (d) int s2 for the first call + x+136u inner: no CSE, worse. Untried: combine (a)'s declaration order with the 96% shape (x+136 expressions inner) plus something that makes CW reuse s2 after scheduling; inline helper; opt_common_subs/opt pragmas; permuter on (a) (pure delay-slot order). */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_RecordsDrawInitials FUN_00335b20_shared_h
#define scene_RecordsDrawScore FUN_00335bf0_shared_h
#define scene_RecordsDrawCharaIcon FUN_00335d40_shared_h
#include "symbols.h"
#undef scene_RecordsDrawInitials
#undef scene_RecordsDrawScore
#undef scene_RecordsDrawCharaIcon

typedef struct { signed char t; signed char pad; short x; short y; } MEnt;
typedef struct { int pad[4]; MEnt *e; } Arg;
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { unsigned short a, b, c; char r[6]; int w; } E16;
typedef struct { unsigned short a, b, c; char r[4]; unsigned short w; } E12;

extern void menu_updateItemExit(Arg *);
extern void gfx_drawUiPart(char *, int, int);
extern void gfx_drawUiPartZ(char *, int, int, int);
extern void gfx_drawUiPartSized(char *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void scene_RecordsDrawCharaIcon(int, int, int);
extern void scene_RecordsDrawInitials(int, int, int);
extern void scene_RecordsDrawScore(int, int, int);
extern char g_3d2290[];
extern char g_3d22e4[];
extern Col g_3d22f0;
extern char g_3d22fc[];
extern unsigned char g_3d2630[];

/* FUN_003356c0 0x3356C0, 1120 bytes */
void FUN_003356c0(Arg *arg)
{
    MEnt *e;
    int x, y, i, m, k;
    int s2;
    char *base;
    volatile Col *c;

    menu_updateItemExit(arg);
    e = arg->e;
    x = e->x;
    y = e->y;
    s2 = x + 136;
    base = g_3d2290;
    switch (e->t) {
    case 0:
        m = g_1dde820;
        if (m == 9) {
            gfx_drawUiPart(base, x, y);
            gfx_drawUiPart(base + 24, x + 136, y);
        } else {
            k = m - 8;
            gfx_drawUiPart(base + g_3d2630[k] * 12, x, y);
        }
        break;
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10:
        i = e->t - 1;
        if (i < 5) {
            gfx_drawUiPart(base + 168, x, y);
            gfx_drawUiPartSized(base + 168, x + 32, y, 224, 64);
            gfx_drawUiPart(base + 180, x + 256, y);
        } else {
            gfx_drawUiPart(base + 156, x, y);
            gfx_drawUiPartSized(base + 168, x + 32, y, 224, 64);
            gfx_drawUiPart(base + 168, x + 256, y);
        }
        gfx_drawUiPart(base + (i + 65) * 12, s2, y + 16);
        switch (g_1dde820) {
        case 8: {
            E16 *p = &((E16 *)g_92ee90)[i];
            scene_RecordsDrawCharaIcon(x, y, p->a);
            scene_RecordsDrawCharaIcon(x + 40, y, p->b);
            scene_RecordsDrawCharaIcon(x + 80, y, p->c);
            scene_RecordsDrawInitials(x + 216, y + 16, (int)p->r);
            scene_RecordsDrawScore(x + 136, y + 32, p->w);
            break;
        }
        case 10: {
            E16 *p = &((E16 *)g_92edf0)[i];
            scene_RecordsDrawCharaIcon(x, y, p->a);
            scene_RecordsDrawCharaIcon(x + 40, y, p->b);
            scene_RecordsDrawCharaIcon(x + 80, y, p->c);
            scene_RecordsDrawInitials(x + 216, y + 16, (int)p->r);
            scene_RecordsDrawScore(x + 136, y + 32, p->w);
            break;
        }
        case 9: {
            E12 *p = &((E12 *)g_92ecd0)[i];
            scene_RecordsDrawCharaIcon(x, y, p->a);
            scene_RecordsDrawCharaIcon(x + 40, y, p->b);
            scene_RecordsDrawCharaIcon(x + 80, y, p->c);
            scene_RecordsDrawInitials(x + 216, y + 16, (int)p->r);
            gfx_drawUiPart(base + 900, x + 136, y + 34);
            scene_RecordsDrawScore(x + 136, y + 32, p->w);
            break;
        }
        case 11: {
            E16 *p = &((E16 *)g_92ed50)[i];
            scene_RecordsDrawCharaIcon(x + 80, y, p->a);
            scene_RecordsDrawInitials(x + 216, y + 16, (int)p->r);
            scene_RecordsDrawScore(x + 136, y + 32, p->w);
            break;
        }
        case 12: {
            E12 *p = &((E12 *)g_92ec50)[i];
            scene_RecordsDrawCharaIcon(x + 80, y, p->a);
            scene_RecordsDrawInitials(x + 216, y + 16, (int)p->r);
            gfx_drawUiPart(base + 900, x + 136, y + 34);
            scene_RecordsDrawScore(x + 136, y + 32, p->w);
            break;
        }
        }
        break;
    case 11:
        gfx_drawUiPart(base + 192, x, y);
        gfx_drawUiPartZ(g_3d22e4, x, y, -22487);
        c = (volatile Col *)&g_3d22f0;
        FUN_00302ea0(x + 32, y - 16, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        gfx_drawUiPartZ(g_3d22fc, x + 96, y, -22487);
        break;
    }
}
