/* NON-MATCHING best attempt: best 99.5%: #pragma opt_returnloopdepthinstatementvalue on (98.5->99.4) + if-block decl order x32,y16,x256,e (->99.5; y16=s1,x256=s0 now right). Left: 3-cycle k/e=s6 (target s3), p=s3 (s2), x32=s2 (s6), plus 1st FUN_00302ea0 arg schedule (target c->d into a2, li a2,-22477 in delay slot). Function-scope decl order no effect; block orders y16,x256,e,x32 98.0, e,x32,y16,x256 99.4. Next: permuter on the pragma version (register-only). */
/* NON-MATCHING best attempt: best 99.5% (2026-12-09): #pragma opt_returnloopdepthinstatementvalue on (98.5->99.4) + block decl order x32,y16,x256,e (->99.5, fixes y16=s1,x256=s0). Left: k/e=s6 (target s3), p=s3 (s2), x32=s2 (s6), and the 1st FUN_00302ea0 arg schedule (target loads c->d into a2 then li a2,-22477 in the delay slot; ours c->d in a4). Function-scope decl order: no effect. Block orders y16,x256,e,x32 (98.0) and e,x32,y16,x256 (99.4) worse.
   Earlier: 98.8%: int k=(unsigned char)(f()?11:9), x256 computed before e, e/x256/x32/y16 declared in the if block. Only regs differ: ours p=s0 (reuses o's reg), x=s1, y=s2, x32=s4, x256=s5, y16=s6; target o=s0,y16=s1,p=s2,k/e=s3,x=s4,y=s5,x32=s6,x256=s0. Tried (98.8%, no gain): y16 at function scope, y16/x256 at function scope with rest in a nested block, register keyword. */
#include "symbols.h"

#pragma opt_returnloopdepthinstatementvalue on

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { char b[12]; } Ent3;
typedef struct { signed char t; char pad; short x; short y; } Inf;
typedef struct { char pad[16]; Inf *inf; } Obj;

extern int pad_isAnyPortDisconnected(void);
extern void menu_updateItemExit(void *);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1980[], g_3d1998[], g_3d19a4[], g_3d19bc[], g_3d19ec[], g_3d1a04[], g_3d1968[];
extern Col g_3d198c, g_3d19b0, g_3d19f8;
extern Ent3 g_3d18f0[];
extern unsigned char g_3d1a38[], g_3d1a48[];
extern unsigned char g_3d1a50[][6];

void scene_MainMenuDrawTask(Obj *o)
{
    int k;
    int y;
    int x;
    Inf *p;
    volatile Col *c;
    k = (unsigned char)(pad_isAnyPortDisconnected() ? 11 : 9);
    menu_updateItemExit(o);
    p = o->inf;
    x = p->x;
    y = p->y;
    if (p->t < 3) {
        int x32;
        int y16;
        int x256;
        Ent3 *e;
        gfx_drawUiPartAlpha(g_3d1980, x, y, 160);
        y16 = y - 16;
        x32 = x + 32;
        c = (volatile Col *)&g_3d198c;
        FUN_00302ea0(x32, y16, -22477, 208, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartAlpha(g_3d1998, x + 240, y, 160);
        gfx_drawUiPart(&g_3d18f0[g_3d1a38[p->t]], x, y);
        x256 = x + 256;
        e = &g_3d18f0[k];
        gfx_drawUiPart(e, x256, y);
        if (g_1dde800 < 3) {
            if (g_1dde800 == p->t) {
                if (g_1dde7f8 == 0) {
                    gfx_drawUiPart(g_3d19ec, x, y);
                    c = (volatile Col *)&g_3d19f8;
                    FUN_00302ea0(x32, y16, -22477, 192, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
                    gfx_drawUiPart(g_3d1a04, x + 224, y);
                    gfx_drawUiPart(&g_3d18f0[g_3d1a38[p->t]], x, y);
                    gfx_drawUiPart(e, x256, y);
                } else {
                    gfx_drawUiPart(&g_3d18f0[g_3d1a48[p->t]], x, y);
                    gfx_drawUiPart(g_3d1968, x256, y);
                }
            }
        }
    } else {
        if (p->t == g_3d1a50[g_1dde7f8][g_1dde800]) {
            gfx_drawUiPart(g_3d19ec, x, y);
            c = (volatile Col *)&g_3d19f8;
            FUN_00302ea0(x + 32, y - 16, -22477, 192, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
            gfx_drawUiPart(g_3d1a04, x + 224, y);
            gfx_drawUiPart(&g_3d18f0[g_3d1a38[p->t]], x, y);
        } else {
            gfx_drawUiPartAlpha(g_3d19a4, x, y, 160);
            c = (volatile Col *)&g_3d19b0;
            FUN_00302ea0(x + 32, y - 16, -22477, 192, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
            gfx_drawUiPartAlpha(g_3d19bc, x + 224, y, 160);
            gfx_drawUiPart(&g_3d18f0[g_3d1a38[p->t]], x, y);
        }
    }
}
