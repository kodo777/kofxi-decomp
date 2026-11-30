/* NON-MATCHING best attempt: best 98.8%: int k=(unsigned char)(f()?11:9); x256=x+256 BEFORE e=&g_3d18f0[k] (95.8->97.2); e/x256/x32/y16 declared inside the if(p->t<3) block (->98.8, fixes o=s0,k/e=s3). Only s-regs differ now: ours p reuses o's s0, x=s1,y=s2,x32=s4,x256=s5,y16=s6; target o=s0,y16=s1,p=s2,x=s4,y=s5,x32=s6,x256=s0 (x256 takes o's reg, p does not). No gain (98.8): y16 at function scope; y16/x256 at function scope with the rest in a nested block; register on y16/x256. Next: permuter (register-only, >=95%). */
/* NON-MATCHING best attempt: best 98.8%: int k=(unsigned char)(f()?11:9), x256 computed before e, e/x256/x32/y16 declared in the if block. Only regs differ: ours p=s0 (reuses o's reg), x=s1, y=s2, x32=s4, x256=s5, y16=s6; target o=s0,y16=s1,p=s2,k/e=s3,x=s4,y=s5,x32=s6,x256=s0. Tried (98.8%, no gain): y16 at function scope, y16/x256 at function scope with rest in a nested block, register keyword. */
#include "symbols.h"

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

void FUN_00330d40(Obj *o)
{
    int y;
    int x;
    int k;
    Inf *p;
    volatile Col *c;
    k = (unsigned char)(pad_isAnyPortDisconnected() ? 11 : 9);
    menu_updateItemExit(o);
    p = o->inf;
    x = p->x;
    y = p->y;
    if (p->t < 3) {
        Ent3 *e;
        int x256;
        int x32;
        int y16;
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
